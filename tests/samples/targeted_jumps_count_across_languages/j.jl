
function f()
    for i in 1:3
        for j in 1:3
            @goto done
            @goto(done)
            @show j
            break
        end
    end
    @label done
end
