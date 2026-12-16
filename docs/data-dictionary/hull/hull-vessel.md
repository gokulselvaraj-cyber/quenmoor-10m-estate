# Hull Vessel

Finance reconciles the hull vessel totals against the ledger at the end of each period.
The nightly batch picks up open hull vessel records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| hull ref | str | 16 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| voyage ref | str | 16 |

Owner: Claims team.
