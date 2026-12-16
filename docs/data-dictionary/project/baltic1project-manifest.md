# Baltic1Project Manifest

The nightly batch picks up open baltic1project manifest records and carries them into the bordereau extract.
Finance reconciles the baltic1project manifest totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| project ref | str | 10 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| voyage ref | str | 16 |

Owner: Finance team.
