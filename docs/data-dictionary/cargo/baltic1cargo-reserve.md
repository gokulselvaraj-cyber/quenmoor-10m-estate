# Baltic1Cargo Reserve

Every change to a baltic1cargo reserve is written to the audit table with the user id and a timestamp.
The baltic1cargo reserve is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| cargo ref | str | 12 |
| rate pct | dec | 7 |
| country code | code | 2 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| status code | code | 3 |
| contact email | str | 80 |
| remarks | str | 120 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| container count | int | 5 |

Owner: Underwriting team.
