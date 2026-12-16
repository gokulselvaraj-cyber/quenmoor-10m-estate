# Nordic Broker Salvage

Every change to a nordic broker salvage is written to the audit table with the user id and a timestamp.
Finance reconciles the nordic broker salvage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| broker ref | str | 12 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| country code | code | 2 |
| vessel name | str | 40 |
| priority | int | 3 |

Owner: Operations team.
