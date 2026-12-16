# Apac1Project Commission

Finance reconciles the apac1project commission totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac1project commission; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| project ref | str | 12 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| effective date | date | 8 |
| vessel name | str | 40 |
| quantity | int | 9 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| container count | int | 5 |

Owner: Underwriting team.
