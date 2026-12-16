# Emea2Storage Deductible

Every change to a emea2storage deductible is written to the audit table with the user id and a timestamp.
Finance reconciles the emea2storage deductible totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| storage ref | str | 12 |
| broker ref | str | 14 |
| insured name | str | 60 |
| treaty ref | str | 12 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| peril code | code | 4 |
| cargo class | code | 4 |
| port of loading | str | 5 |

Owner: Finance team.
