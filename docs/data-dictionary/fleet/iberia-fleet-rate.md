# Iberia Fleet Rate

Underwriting authority limits apply to the iberia fleet rate; amounts above the limit go to a referral queue.
Every change to a iberia fleet rate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| fleet ref | str | 16 |
| created ts | ts | 26 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |
| country code | code | 2 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| net amount | dec | 15 |

Owner: Finance team.
