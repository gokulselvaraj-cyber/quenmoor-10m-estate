# Apac1Offshore Endorsement

Every change to a apac1offshore endorsement is written to the audit table with the user id and a timestamp.
Finance reconciles the apac1offshore endorsement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| offshore ref | str | 16 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |
| line count | int | 5 |
| voyage ref | str | 16 |
| status code | code | 3 |
| effective date | date | 8 |
| created by | str | 12 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |

Owner: Finance team.
