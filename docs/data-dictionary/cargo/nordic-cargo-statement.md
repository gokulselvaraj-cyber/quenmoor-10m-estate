# Nordic Cargo Statement

Every change to a nordic cargo statement is written to the audit table with the user id and a timestamp.
Every change to a nordic cargo statement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| cargo ref | str | 12 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| peril code | code | 4 |
| vessel name | str | 40 |
| line count | int | 5 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| treaty ref | str | 12 |

Owner: Finance team.
