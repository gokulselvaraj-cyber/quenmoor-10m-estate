# Nordic Transit Salvage

The nightly batch picks up open nordic transit salvage records and carries them into the bordereau extract.
Finance reconciles the nordic transit salvage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| transit ref | str | 12 |
| gross amount | dec | 15 |
| container count | int | 5 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| country code | code | 2 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| status code | code | 3 |

Owner: Claims team.
