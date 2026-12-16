# Cargo Vessel

Every change to a cargo vessel is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the cargo vessel; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| cargo ref | str | 10 |
| peril code | code | 4 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| vessel name | str | 40 |

Owner: Finance team.
