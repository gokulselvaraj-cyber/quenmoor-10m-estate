# Baltic Hull Retrocession

Every change to a baltic hull retrocession is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic hull retrocession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| hull ref | str | 10 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| created ts | ts | 26 |
| currency code | code | 3 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |

Owner: Operations team.
