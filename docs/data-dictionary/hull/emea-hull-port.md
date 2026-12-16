# Emea Hull Port

The emea hull port is created when the broker binds cover and is closed once the final settlement is posted.
The emea hull port is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| hull ref | str | 10 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| port of loading | str | 5 |
| insured name | str | 60 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| cargo class | code | 4 |

Owner: Reinsurance team.
