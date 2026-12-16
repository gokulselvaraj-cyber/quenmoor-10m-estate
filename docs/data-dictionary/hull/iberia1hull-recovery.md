# Iberia1Hull Recovery

Every change to a iberia1hull recovery is written to the audit table with the user id and a timestamp.
Finance reconciles the iberia1hull recovery totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| hull ref | str | 10 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| created by | str | 12 |
| contact email | str | 80 |
| effective date | date | 8 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| insured name | str | 60 |
| line count | int | 5 |

Owner: Underwriting team.
