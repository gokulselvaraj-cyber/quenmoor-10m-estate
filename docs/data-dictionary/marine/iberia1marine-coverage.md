# Iberia1Marine Coverage

The iberia1marine coverage is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia1marine coverage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| marine ref | str | 16 |
| port of loading | str | 5 |
| insured name | str | 60 |
| status code | code | 3 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| created by | str | 12 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| net amount | dec | 15 |

Owner: Underwriting team.
