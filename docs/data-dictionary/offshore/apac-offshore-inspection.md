# Apac Offshore Inspection

Finance reconciles the apac offshore inspection totals against the ledger at the end of each period.
The apac offshore inspection is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| offshore ref | str | 12 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| line count | int | 5 |
| insured name | str | 60 |
| settlement date | date | 8 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| quantity | int | 9 |

Owner: Reinsurance team.
