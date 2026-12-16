# Gulf1Hull Premium

The gulf1hull premium is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf1hull premium records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| hull ref | str | 16 |
| created ts | ts | 26 |
| status code | code | 3 |
| broker ref | str | 14 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| effective date | date | 8 |

Owner: Claims team.
