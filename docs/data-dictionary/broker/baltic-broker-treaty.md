# Baltic Broker Treaty

The nightly batch picks up open baltic broker treaty records and carries them into the bordereau extract.
Finance reconciles the baltic broker treaty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| broker ref | str | 12 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| line count | int | 5 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| container count | int | 5 |
| status code | code | 3 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| effective date | date | 8 |

Owner: Claims team.
