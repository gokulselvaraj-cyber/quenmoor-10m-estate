# Emea2Reinsurance Exclusion

The emea2reinsurance exclusion is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea2reinsurance exclusion totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| reinsurance ref | str | 10 |
| priority | int | 3 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| status code | code | 3 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
