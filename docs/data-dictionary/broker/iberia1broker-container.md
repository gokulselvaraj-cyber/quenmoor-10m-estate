# Iberia1Broker Container

Every change to a iberia1broker container is written to the audit table with the user id and a timestamp.
Finance reconciles the iberia1broker container totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| broker ref | str | 16 |
| status code | code | 3 |
| priority | int | 3 |
| lien flag | bool | 1 |
| line count | int | 5 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| expiry date | date | 8 |

Owner: Finance team.
