# Baltic1Transit Cancellation

The nightly batch picks up open baltic1transit cancellation records and carries them into the bordereau extract.
Finance reconciles the baltic1transit cancellation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| transit ref | str | 16 |
| net amount | dec | 15 |
| created by | str | 12 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| line count | int | 5 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |

Owner: Finance team.
