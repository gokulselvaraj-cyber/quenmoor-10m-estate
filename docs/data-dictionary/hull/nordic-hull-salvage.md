# Nordic Hull Salvage

Finance reconciles the nordic hull salvage totals against the ledger at the end of each period.
The nightly batch picks up open nordic hull salvage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| hull ref | str | 12 |
| container count | int | 5 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| created ts | ts | 26 |

Owner: Underwriting team.
