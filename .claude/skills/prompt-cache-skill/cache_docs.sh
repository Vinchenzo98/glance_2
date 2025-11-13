#!/bin/bash

# Read and combine all markdown files
CACHED_MD_FILES="# ARCHITECTURE PHASE 1
$(cat ../../ARCHITECTURE_PHASE1.md)

# ARCHITECTURE PHASE 2
$(cat ../../ARCHITECTURE_PHASE2.md)

# PROJECT PLAN
$(cat ../../PROJECT_PLAN.md)"

# Make the API call with cached content
curl https://api.anthropic.com/v1/messages \
  -H "content-type: application/json" \
  -H "x-api-key: $ANTHROPIC_API_KEY" \
  -H "anthropic-version: 2023-06-01" \
  -d '{
    "model": "claude-sonnet-4-20250514",
    "max_tokens": 1024,
    "system": [
      {
        "type": "text",
        ttl: "1h",
        "text": "'"$CACHED_MD_FILES"'",
        "cache_control": {"type": "ephemeral"}
      }
    ],
    "messages": [
      {
        "role": "user",
        "content": "Based on the cached architecture and project plan, what is the next step?"
      }
    ]
  }'