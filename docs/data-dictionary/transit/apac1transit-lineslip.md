# Apac1Transit Lineslip

Finance reconciles the apac1transit lineslip totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac1transit lineslip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| transit ref | str | 12 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| effective date | date | 8 |
| priority | int | 3 |

Owner: Operations team.
