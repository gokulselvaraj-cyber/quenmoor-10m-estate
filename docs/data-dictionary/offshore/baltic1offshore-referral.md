# Baltic1Offshore Referral

The baltic1offshore referral is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic1offshore referral records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| offshore ref | str | 10 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| quantity | int | 9 |
| insured name | str | 60 |
| contact email | str | 80 |

Owner: Operations team.
