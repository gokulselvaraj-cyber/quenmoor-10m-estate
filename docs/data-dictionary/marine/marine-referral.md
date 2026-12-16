# Marine Referral

The marine referral is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open marine referral records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| marine ref | str | 10 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| status code | code | 3 |
| expiry date | date | 8 |

Owner: Operations team.
