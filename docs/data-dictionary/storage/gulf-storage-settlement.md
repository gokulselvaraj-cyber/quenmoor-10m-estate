# Gulf Storage Settlement

Every change to a gulf storage settlement is written to the audit table with the user id and a timestamp.
Every change to a gulf storage settlement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| storage ref | str | 16 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| created by | str | 12 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| country code | code | 2 |
| port of discharge | str | 5 |

Owner: Finance team.
