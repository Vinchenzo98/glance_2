# Agent Coordination Rules

## Core Principles
1. **ALWAYS follow project_plan.md** - This is the source of truth
2. **After each phase completion:**
   - Create a phase summary document
   - Document what was completed
   - Share with other agents for context continuity

## Agent Assignment Strategy/co


### Scaffolding Agent
**Use for:** Building project structure
- Create directory structure
- Generate empty files and classes
- Set up boilerplate code
**Trigger:** During ARCHITECTURE_PHASE_1.md and ARCHITECTURE_PHASE_2.md

### Coding Agent
**Use for:** Implementation tasks
- Writing functional code
- Implementing business logic
- Adding features
**Trigger:** Any coding task after scaffolding is complete

### Debugging Agent
**Use for:** Troubleshooting
- Fixing bugs
- Resolving errors
- Performance issues
**Trigger:** When code doesn't work as expected

### Code Review Agent
**Use for:** Quality assurance
- Reviewing completed code
- Checking best practices
- Ensuring code quality
**Trigger:** After coding tasks are complete, before marking phase as done

## Failover Protocol
**If an agent crashes or becomes unavailable:**
1. Primary agent takes over
2. Select the most suitable remaining agent for the task
3. Continue from last documented phase summary
4. Document the agent switch in the phase summary

## Workflow Example
```
Phase 1 Start → Scaffolding Agent → Phase 1 Summary → 
Phase 2 Start → Coding Agent → Debugging Agent (if needed) → 
Code Review Agent → Phase 2 Summary → Phase 3 Start...
```