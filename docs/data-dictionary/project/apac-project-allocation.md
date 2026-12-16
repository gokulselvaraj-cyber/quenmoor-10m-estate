# Apac Project Allocation

The apac project allocation is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the apac project allocation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| project ref | str | 16 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| container count | int | 5 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |

Owner: Reinsurance team.
