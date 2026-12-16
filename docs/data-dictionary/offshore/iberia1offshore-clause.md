# Iberia1Offshore Clause

Finance reconciles the iberia1offshore clause totals against the ledger at the end of each period.
The nightly batch picks up open iberia1offshore clause records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| offshore ref | str | 12 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| approved flag | bool | 1 |
| country code | code | 2 |
| created by | str | 12 |
| expiry date | date | 8 |

Owner: Operations team.
