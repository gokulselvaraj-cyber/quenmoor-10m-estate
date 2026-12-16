# Levant2Fleet Rate

Every change to a levant2fleet rate is written to the audit table with the user id and a timestamp.
The levant2fleet rate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| fleet ref | str | 10 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| created ts | ts | 26 |

Owner: Claims team.
