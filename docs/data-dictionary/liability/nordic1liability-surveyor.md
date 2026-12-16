# Nordic1Liability Surveyor

The nordic1liability surveyor is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic1liability surveyor records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| liability ref | str | 10 |
| broker ref | str | 14 |
| container count | int | 5 |
| reserve amount | dec | 15 |
| remarks | str | 120 |
| status code | code | 3 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| created by | str | 12 |
| cargo class | code | 4 |
| gross amount | dec | 15 |

Owner: Operations team.
