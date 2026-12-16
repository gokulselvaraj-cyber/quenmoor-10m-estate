# Nordic1Cargo Exclusion

The nightly batch picks up open nordic1cargo exclusion records and carries them into the bordereau extract.
Finance reconciles the nordic1cargo exclusion totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| cargo ref | str | 12 |
| priority | int | 3 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| created by | str | 12 |
| line count | int | 5 |
| peril code | code | 4 |

Owner: Claims team.
