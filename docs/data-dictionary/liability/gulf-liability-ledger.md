# Gulf Liability Ledger

Finance reconciles the gulf liability ledger totals against the ledger at the end of each period.
The nightly batch picks up open gulf liability ledger records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| liability ref | str | 16 |
| priority | int | 3 |
| expiry date | date | 8 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| broker ref | str | 14 |
| net amount | dec | 15 |

Owner: Finance team.
