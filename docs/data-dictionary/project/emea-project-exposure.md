# Emea Project Exposure

The emea project exposure is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea project exposure totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| project ref | str | 16 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| country code | code | 2 |
| settlement date | date | 8 |
| status code | code | 3 |
| container count | int | 5 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| gross amount | dec | 15 |

Owner: Underwriting team.
