# Gulf Offshore Ledger

The nightly batch picks up open gulf offshore ledger records and carries them into the bordereau extract.
Every change to a gulf offshore ledger is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| offshore ref | str | 12 |
| line count | int | 5 |
| expiry date | date | 8 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |

Owner: Finance team.
