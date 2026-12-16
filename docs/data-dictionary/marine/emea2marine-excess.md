# Emea2Marine Excess

Finance reconciles the emea2marine excess totals against the ledger at the end of each period.
The emea2marine excess is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| marine ref | str | 10 |
| remarks | str | 120 |
| country code | code | 2 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| line count | int | 5 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| status code | code | 3 |

Owner: Operations team.
