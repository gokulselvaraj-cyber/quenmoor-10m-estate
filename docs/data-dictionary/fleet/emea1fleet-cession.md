# Emea1Fleet Cession

Every change to a emea1fleet cession is written to the audit table with the user id and a timestamp.
Finance reconciles the emea1fleet cession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| fleet ref | str | 12 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| cargo class | code | 4 |
| effective date | date | 8 |
| currency code | code | 3 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| country code | code | 2 |

Owner: Finance team.
