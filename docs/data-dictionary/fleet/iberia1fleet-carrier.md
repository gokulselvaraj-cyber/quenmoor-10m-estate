# Iberia1Fleet Carrier

Finance reconciles the iberia1fleet carrier totals against the ledger at the end of each period.
The iberia1fleet carrier is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| fleet ref | str | 12 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| container count | int | 5 |
| insured name | str | 60 |
| vessel name | str | 40 |
| country code | code | 2 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |

Owner: Underwriting team.
