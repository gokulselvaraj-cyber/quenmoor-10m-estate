# Gulf Broker Claim

The nightly batch picks up open gulf broker claim records and carries them into the bordereau extract.
The gulf broker claim is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| broker ref | str | 16 |
| updated ts | ts | 26 |
| line count | int | 5 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| tax amount | dec | 13 |
| country code | code | 2 |
| treaty ref | str | 12 |

Owner: Operations team.
