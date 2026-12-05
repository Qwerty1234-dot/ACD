# EXP 2 - Instructions

1. Open JFLAP -> Finite Automaton.
   - Create states q0, q1, q2.
   - Make q0 initial and q2 final.
   - Add transitions:
     - q0 -> q1 : S
     - q1 -> q2 : [0-9]
     - q2 -> q2 : [0-9]
   - Test strings such as S123, S9, S, and SA12.
   - Select Convert -> Convert FA to Regular Expression.
   - Perform State Elimination as guided by JFLAP.
   - Note the equivalent Regular Expression: S[0-9]+.
   - Verify that the NFA and RE accept the same language.
   - Record the diagram, RE, test cases, and result.
