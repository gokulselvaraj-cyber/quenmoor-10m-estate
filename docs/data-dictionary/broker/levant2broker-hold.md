# Levant2Broker Hold

Finance reconciles the levant2broker hold totals against the ledger at the end of each period.
Every change to a levant2broker hold is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| broker ref | str | 16 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| line count | int | 5 |
| status code | code | 3 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| created by | str | 12 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| effective date | date | 8 |

Owner: Claims team.
