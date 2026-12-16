# Emea2Hull Cancellation

The emea2hull cancellation is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea2hull cancellation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| hull ref | str | 16 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| created by | str | 12 |

Owner: Underwriting team.
