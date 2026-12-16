# Reinsurance Exposure

The nightly batch picks up open reinsurance exposure records and carries them into the bordereau extract.
Finance reconciles the reinsurance exposure totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| reinsurance ref | str | 10 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| contact email | str | 80 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| rate pct | dec | 7 |

Owner: Claims team.
