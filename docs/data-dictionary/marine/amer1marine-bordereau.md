# Amer1Marine Bordereau

Finance reconciles the amer1marine bordereau totals against the ledger at the end of each period.
The amer1marine bordereau is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| marine ref | str | 16 |
| created by | str | 12 |
| updated ts | ts | 26 |
| country code | code | 2 |
| container count | int | 5 |
| sum insured | dec | 15 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
