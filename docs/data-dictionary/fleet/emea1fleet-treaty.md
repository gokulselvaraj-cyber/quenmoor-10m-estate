# Emea1Fleet Treaty

Finance reconciles the emea1fleet treaty totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea1fleet treaty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| fleet ref | str | 16 |
| effective date | date | 8 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| cargo class | code | 4 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| updated ts | ts | 26 |

Owner: Claims team.
