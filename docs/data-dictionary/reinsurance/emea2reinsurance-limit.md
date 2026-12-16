# Emea2Reinsurance Limit

The emea2reinsurance limit is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea2reinsurance limit totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| reinsurance ref | str | 16 |
| broker ref | str | 14 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Finance team.
