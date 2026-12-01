#include "Command/CommandRunner/commandRunner.h"

std::unique_ptr<Result> CommandRunner::run(Command& cmd,
                                           FileSystem& fs) {
    Result result = cmd.validate();
    if (!result.success) {
        return std::make_unique<Result>(result);
    }

    return cmd.execute(fs);
}
