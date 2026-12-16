# Gulf Marine Hold

Every change to a gulf marine hold is written to the audit table with the user id and a timestamp.
The gulf marine hold is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| marine ref | str | 12 |
| created by | str | 12 |
| quantity | int | 9 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| remarks | str | 120 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
