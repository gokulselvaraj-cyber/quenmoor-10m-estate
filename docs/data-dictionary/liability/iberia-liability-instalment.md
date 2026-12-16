# Iberia Liability Instalment

Every change to a iberia liability instalment is written to the audit table with the user id and a timestamp.
Finance reconciles the iberia liability instalment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| liability ref | str | 10 |
| insured name | str | 60 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| line count | int | 5 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |

Owner: Finance team.
