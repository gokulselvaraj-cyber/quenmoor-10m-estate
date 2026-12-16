# Amer1Storage Commission

The amer1storage commission is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the amer1storage commission totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| storage ref | str | 16 |
| sum insured | dec | 15 |
| status code | code | 3 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| country code | code | 2 |
| line count | int | 5 |

Owner: Reinsurance team.
