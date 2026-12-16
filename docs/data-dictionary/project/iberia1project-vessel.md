# Iberia1Project Vessel

Every change to a iberia1project vessel is written to the audit table with the user id and a timestamp.
Finance reconciles the iberia1project vessel totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| project ref | str | 10 |
| insured name | str | 60 |
| effective date | date | 8 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
