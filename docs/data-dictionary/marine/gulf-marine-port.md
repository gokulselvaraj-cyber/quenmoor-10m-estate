# Gulf Marine Port

Every change to a gulf marine port is written to the audit table with the user id and a timestamp.
Finance reconciles the gulf marine port totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| marine ref | str | 10 |
| port of discharge | str | 5 |
| created by | str | 12 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |
| status code | code | 3 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| voyage ref | str | 16 |

Owner: Finance team.
