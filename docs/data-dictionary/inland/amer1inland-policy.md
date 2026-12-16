# Amer1Inland Policy

The nightly batch picks up open amer1inland policy records and carries them into the bordereau extract.
The amer1inland policy is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| inland ref | str | 12 |
| treaty ref | str | 12 |
| container count | int | 5 |
| created by | str | 12 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| status code | code | 3 |
| broker ref | str | 14 |

Owner: Operations team.
