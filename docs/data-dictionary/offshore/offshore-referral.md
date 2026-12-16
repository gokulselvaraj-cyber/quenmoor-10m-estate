# Offshore Referral

The offshore referral is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open offshore referral records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| offshore ref | str | 16 |
| gross weight kg | dec | 11 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| updated ts | ts | 26 |
| country code | code | 2 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| container count | int | 5 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| broker ref | str | 14 |

Owner: Underwriting team.
