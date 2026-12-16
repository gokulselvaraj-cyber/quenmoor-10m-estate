# Baltic1Marine Binder

Finance reconciles the baltic1marine binder totals against the ledger at the end of each period.
The nightly batch picks up open baltic1marine binder records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| marine ref | str | 16 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| created by | str | 12 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| status code | code | 3 |

Owner: Finance team.
