# Baltic Offshore Cession

Underwriting authority limits apply to the baltic offshore cession; amounts above the limit go to a referral queue.
Finance reconciles the baltic offshore cession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| offshore ref | str | 16 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| created by | str | 12 |
| created ts | ts | 26 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| country code | code | 2 |

Owner: Finance team.
