# Emea Cargo Excess

Finance reconciles the emea cargo excess totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea cargo excess; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| cargo ref | str | 10 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| line count | int | 5 |
| priority | int | 3 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| broker ref | str | 14 |

Owner: Finance team.
