# Nordic Hull Tariff

Every change to a nordic hull tariff is written to the audit table with the user id and a timestamp.
Finance reconciles the nordic hull tariff totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| hull ref | str | 12 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |
| country code | code | 2 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| expiry date | date | 8 |

Owner: Finance team.
