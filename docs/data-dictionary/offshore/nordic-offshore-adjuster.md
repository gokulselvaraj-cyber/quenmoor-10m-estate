# Nordic Offshore Adjuster

The nightly batch picks up open nordic offshore adjuster records and carries them into the bordereau extract.
Finance reconciles the nordic offshore adjuster totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| offshore ref | str | 16 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| container count | int | 5 |
| effective date | date | 8 |

Owner: Finance team.
