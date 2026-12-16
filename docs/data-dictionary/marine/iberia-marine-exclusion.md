# Iberia Marine Exclusion

Finance reconciles the iberia marine exclusion totals against the ledger at the end of each period.
The iberia marine exclusion is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| marine ref | str | 12 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| priority | int | 3 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| cargo class | code | 4 |
| status code | code | 3 |

Owner: Claims team.
