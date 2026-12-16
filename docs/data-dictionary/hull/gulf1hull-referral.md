# Gulf1Hull Referral

Every change to a gulf1hull referral is written to the audit table with the user id and a timestamp.
Finance reconciles the gulf1hull referral totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| hull ref | str | 12 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |

Owner: Claims team.
