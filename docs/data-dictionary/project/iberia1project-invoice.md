# Iberia1Project Invoice

Finance reconciles the iberia1project invoice totals against the ledger at the end of each period.
Every change to a iberia1project invoice is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| project ref | str | 16 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| container count | int | 5 |

Owner: Claims team.
