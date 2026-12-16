# Emea2Reinsurance Surveyor

Every change to a emea2reinsurance surveyor is written to the audit table with the user id and a timestamp.
Finance reconciles the emea2reinsurance surveyor totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| reinsurance ref | str | 16 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| country code | code | 2 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |

Owner: Finance team.
