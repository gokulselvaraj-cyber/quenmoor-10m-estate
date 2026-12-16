# Apac Fleet Lineslip

Every change to a apac fleet lineslip is written to the audit table with the user id and a timestamp.
Finance reconciles the apac fleet lineslip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| fleet ref | str | 12 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| gross amount | dec | 15 |

Owner: Operations team.
