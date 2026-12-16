# Gulf1Marine Referral

Every change to a gulf1marine referral is written to the audit table with the user id and a timestamp.
The gulf1marine referral is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| marine ref | str | 12 |
| status code | code | 3 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| currency code | code | 3 |
| broker ref | str | 14 |

Owner: Underwriting team.
