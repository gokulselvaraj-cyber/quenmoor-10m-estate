# Baltic1Liability Binder

The nightly batch picks up open baltic1liability binder records and carries them into the bordereau extract.
Every change to a baltic1liability binder is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| liability ref | str | 12 |
| settlement date | date | 8 |
| country code | code | 2 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| cargo class | code | 4 |
| line count | int | 5 |
| expiry date | date | 8 |
| port of loading | str | 5 |

Owner: Finance team.
