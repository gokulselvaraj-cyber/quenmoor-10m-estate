# Gulf Marine Quote

Finance reconciles the gulf marine quote totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf marine quote; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| marine ref | str | 12 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| status code | code | 3 |
| settlement date | date | 8 |
| quantity | int | 9 |
| vessel name | str | 40 |
| line count | int | 5 |
| gross amount | dec | 15 |
| container count | int | 5 |

Owner: Operations team.
