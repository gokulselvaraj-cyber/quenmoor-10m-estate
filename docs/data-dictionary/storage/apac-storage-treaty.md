# Apac Storage Treaty

The apac storage treaty is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the apac storage treaty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| storage ref | str | 16 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |
| status code | code | 3 |
| contact email | str | 80 |

Owner: Claims team.
