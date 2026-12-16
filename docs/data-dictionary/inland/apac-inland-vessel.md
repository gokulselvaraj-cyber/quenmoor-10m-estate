# Apac Inland Vessel

Every change to a apac inland vessel is written to the audit table with the user id and a timestamp.
Every change to a apac inland vessel is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| inland ref | str | 12 |
| line count | int | 5 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| priority | int | 3 |
| container count | int | 5 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |

Owner: Finance team.
