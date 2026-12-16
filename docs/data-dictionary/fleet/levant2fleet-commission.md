# Levant2Fleet Commission

The levant2fleet commission is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a levant2fleet commission is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| fleet ref | str | 10 |
| country code | code | 2 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| sum insured | dec | 15 |

Owner: Finance team.
