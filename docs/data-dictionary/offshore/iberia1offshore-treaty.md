# Iberia1Offshore Treaty

Finance reconciles the iberia1offshore treaty totals against the ledger at the end of each period.
The nightly batch picks up open iberia1offshore treaty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| offshore ref | str | 10 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| currency code | code | 3 |
| broker ref | str | 14 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| line count | int | 5 |
| port of loading | str | 5 |
| container count | int | 5 |
| peril code | code | 4 |

Owner: Operations team.
