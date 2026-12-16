# Iberia1Marine Lineslip

Every change to a iberia1marine lineslip is written to the audit table with the user id and a timestamp.
Every change to a iberia1marine lineslip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| marine ref | str | 10 |
| effective date | date | 8 |
| remarks | str | 120 |
| country code | code | 2 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| container count | int | 5 |

Owner: Finance team.
