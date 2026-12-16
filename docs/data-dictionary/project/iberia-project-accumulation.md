# Iberia Project Accumulation

Every change to a iberia project accumulation is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia project accumulation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| project ref | str | 16 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| created ts | ts | 26 |
| insured name | str | 60 |
| priority | int | 3 |
| net amount | dec | 15 |
| lien flag | bool | 1 |

Owner: Finance team.
