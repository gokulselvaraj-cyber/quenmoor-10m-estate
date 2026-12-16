# Amer1Marine Inspection

Finance reconciles the amer1marine inspection totals against the ledger at the end of each period.
The amer1marine inspection is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| marine ref | str | 12 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| priority | int | 3 |
| status code | code | 3 |

Owner: Reinsurance team.
