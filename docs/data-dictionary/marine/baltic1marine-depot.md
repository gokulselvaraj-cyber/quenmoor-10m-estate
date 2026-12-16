# Baltic1Marine Depot

Finance reconciles the baltic1marine depot totals against the ledger at the end of each period.
The nightly batch picks up open baltic1marine depot records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| marine ref | str | 12 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| peril code | code | 4 |
| port of loading | str | 5 |
| voyage ref | str | 16 |

Owner: Reinsurance team.
