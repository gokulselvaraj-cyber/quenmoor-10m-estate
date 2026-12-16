# Baltic Fleet Hold

Every change to a baltic fleet hold is written to the audit table with the user id and a timestamp.
The baltic fleet hold is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| fleet ref | str | 12 |
| container count | int | 5 |
| vessel name | str | 40 |
| broker ref | str | 14 |
| created by | str | 12 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| approved flag | bool | 1 |
| country code | code | 2 |
| lien flag | bool | 1 |

Owner: Reinsurance team.
