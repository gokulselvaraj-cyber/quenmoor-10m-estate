# Gulf Transit Referral

The nightly batch picks up open gulf transit referral records and carries them into the bordereau extract.
The gulf transit referral is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| transit ref | str | 16 |
| tax amount | dec | 13 |
| country code | code | 2 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| container count | int | 5 |
| expiry date | date | 8 |
| line count | int | 5 |
| voyage ref | str | 16 |
| created by | str | 12 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |

Owner: Operations team.
