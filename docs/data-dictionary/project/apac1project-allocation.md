# Apac1Project Allocation

Underwriting authority limits apply to the apac1project allocation; amounts above the limit go to a referral queue.
The apac1project allocation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| project ref | str | 12 |
| net amount | dec | 15 |
| created by | str | 12 |
| remarks | str | 120 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |

Owner: Finance team.
