# Baltic Offshore Port

Every change to a baltic offshore port is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic offshore port; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| offshore ref | str | 16 |
| created ts | ts | 26 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| created by | str | 12 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |

Owner: Underwriting team.
