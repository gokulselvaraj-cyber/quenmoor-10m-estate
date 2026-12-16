# Nordic1Marine Rate

Finance reconciles the nordic1marine rate totals against the ledger at the end of each period.
The nightly batch picks up open nordic1marine rate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| marine ref | str | 16 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| port of discharge | str | 5 |
| created by | str | 12 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| line count | int | 5 |
| gross weight kg | dec | 11 |

Owner: Operations team.
