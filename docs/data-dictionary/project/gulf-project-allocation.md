# Gulf Project Allocation

Underwriting authority limits apply to the gulf project allocation; amounts above the limit go to a referral queue.
Finance reconciles the gulf project allocation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| project ref | str | 10 |
| lien flag | bool | 1 |
| created by | str | 12 |
| effective date | date | 8 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| line count | int | 5 |
| cargo class | code | 4 |
| container count | int | 5 |
| insured name | str | 60 |

Owner: Claims team.
