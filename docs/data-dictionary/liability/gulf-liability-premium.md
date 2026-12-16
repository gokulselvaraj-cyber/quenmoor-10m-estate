# Gulf Liability Premium

The nightly batch picks up open gulf liability premium records and carries them into the bordereau extract.
Finance reconciles the gulf liability premium totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| liability ref | str | 12 |
| contact email | str | 80 |
| insured name | str | 60 |
| treaty ref | str | 12 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| country code | code | 2 |
| settlement date | date | 8 |

Owner: Claims team.
