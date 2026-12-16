# Iberia Marine Salvage

The nightly batch picks up open iberia marine salvage records and carries them into the bordereau extract.
Finance reconciles the iberia marine salvage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| marine ref | str | 12 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| container count | int | 5 |
| peril code | code | 4 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| broker ref | str | 14 |
| sum insured | dec | 15 |

Owner: Operations team.
