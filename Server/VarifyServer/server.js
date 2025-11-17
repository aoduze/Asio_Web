const grpc = require('@grpc/grpc-js');
const { v4: uuidv4 } = require('uuid');
const emailModule = require("./email") // 引入我们刚写的 email.js
const message_proto = require("./proto") // 引入加载好的 gRPC 定义
const const_module = require("./const") // 引入错误码定义
const redis_module = require("./redis")

// 1. gRPC 服务函数的真正实现
//    这个函数名 GetVarifyCode 必须和 .proto 文件里定义的一致
async function GetVarifyCode(call, callback) {
    try {
        let email = call.request.email; // 从 gRPC 请求中取出 email
        let uniqueId = uuidv4(); // 生成一个随机验证码
        let text_str = '您的验证码为' + uniqueId + '请三分钟内完成注册';

        // 邮件选项
        // 发送邮箱，目标邮箱，邮箱主题，邮件正文
        let mailOptions = {
            from: '2417206676@qq.com',
            to: email,
            subject: '验证码',
            text: text_str,
        };

        // 2. 关键：调用发邮件函数
        //    await 关键字必须用在 async 函数里
        //    它会“暂停”当前函数，直到 Promise (emailModule.SendMail) 完成
        let send_res = await emailModule.SendMail(mailOptions);

        // 3. gRPC 回调：告诉 C++ 客户端“我成功了”
        callback(null, { email: email, error: const_module.Errors.Success });

    } catch (error) {
        // 4. gRPC 回调：告诉 C++ 客户端“我失败了”
        callback(null, { email: call.request.email, error: const_module.Errors.Exception });
    }
}

// 先查询，没有我们在创建并写入
async function GetVarifyCode(call, callback) {
    console.log("email is ", call.request.email)
    try {
        let query_res = await redis_module.GetRedis(const_module.code_prefix + call.request.email);
        console.log("query_res is ", query_res)
        let uniqueId = query_res;
        // 没查到我们就创建一个新的, 写入redis
        if (query_res == null) {
            uniqueId = uuidv4();
            if (uniqueId.length > 4) {
                uniqueId = uniqueId.substring(0, 4);
            }
            // 我们验证码只要四位就好了，所以substring
            let bres = await redis_module.SetRedisExpire(const_module.code_prefix + call.request.email, uniqueId, 600)
            if (!bres) {
                callback(null, {
                    email: call.request.email,
                    error: const_module.Errors.RedisErr
                });
                return;
            }
        }

        console.log("uniqueId is ", uniqueId)
        let text_str = '您的验证码为' + uniqueId + '请三分钟内完成注册'
        //发送邮件
        let mailOptions = {
            from: '2417206676@qq.com',
            to: call.request.email,
            subject: '验证码',
            text: text_str,
        };

        let send_res = await emailModule.SendMail(mailOptions);
        console.log("send res is ", send_res)

        callback(null, {
            email: call.request.email,
            error: const_module.Errors.Success
        });


    } catch (error) {
        console.log("catch error is ", error)

        callback(null, {
            email: call.request.email,
            error: const_module.Errors.Exception
        });
    }

}

// 5. "main" 函数
function main() {
    var server = new grpc.Server(); // 创建 gRPC 服务器

    // 注册服务：把 .proto 里的 "VarifyService" 和
    // 我们上面写的 "GetVarifyCode" 函数实现绑定起来
    server.addService(message_proto.VarifyService.service, {
        GetVarifyCode: GetVarifyCode
    });

    // 监听 50051 端口
    server.bindAsync('0.0.0.0:50051', grpc.ServerCredentials.createInsecure(), () => {
        console.log('grpc server started');
    });
}

main();