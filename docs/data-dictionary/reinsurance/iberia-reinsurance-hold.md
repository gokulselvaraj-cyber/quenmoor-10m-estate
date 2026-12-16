# Iberia Reinsurance Hold

Every change to a iberia reinsurance hold is written to the audit table with the user id and a timestamp.
Finance reconciles the iberia reinsurance hold totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| reinsurance ref | str | 10 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| created by | str | 12 |
| currency code | code | 3 |
| created ts | ts | 26 |
| line count | int | 5 |
| quantity | int | 9 |
| vessel name | str | 40 |

Owner: Reinsurance team.
