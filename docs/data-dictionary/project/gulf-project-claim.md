# Gulf Project Claim

Underwriting authority limits apply to the gulf project claim; amounts above the limit go to a referral queue.
Finance reconciles the gulf project claim totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| project ref | str | 10 |
| voyage ref | str | 16 |
| priority | int | 3 |
| net amount | dec | 15 |
| created by | str | 12 |
| line count | int | 5 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| created ts | ts | 26 |

Owner: Finance team.
