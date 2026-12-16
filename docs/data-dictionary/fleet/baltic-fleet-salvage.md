# Baltic Fleet Salvage

The nightly batch picks up open baltic fleet salvage records and carries them into the bordereau extract.
Finance reconciles the baltic fleet salvage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| fleet ref | str | 16 |
| expiry date | date | 8 |
| container count | int | 5 |
| effective date | date | 8 |
| broker ref | str | 14 |
| currency code | code | 3 |
| peril code | code | 4 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| remarks | str | 120 |

Owner: Underwriting team.
