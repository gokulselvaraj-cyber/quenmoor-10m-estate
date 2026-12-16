# Nordic Reinsurance Exclusion

Every change to a nordic reinsurance exclusion is written to the audit table with the user id and a timestamp.
Every change to a nordic reinsurance exclusion is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| reinsurance ref | str | 16 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |

Owner: Finance team.
