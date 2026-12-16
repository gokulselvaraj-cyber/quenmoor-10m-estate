# Apac Cargo Shipment

Every change to a apac cargo shipment is written to the audit table with the user id and a timestamp.
Finance reconciles the apac cargo shipment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| cargo ref | str | 16 |
| settlement date | date | 8 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| updated ts | ts | 26 |
| container count | int | 5 |

Owner: Claims team.
