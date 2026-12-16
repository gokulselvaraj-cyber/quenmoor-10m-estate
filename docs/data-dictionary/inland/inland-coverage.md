# Inland Coverage

Underwriting authority limits apply to the inland coverage; amounts above the limit go to a referral queue.
The inland coverage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| inland ref | str | 12 |
| expiry date | date | 8 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| created by | str | 12 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| priority | int | 3 |
| insured name | str | 60 |
| vessel name | str | 40 |

Owner: Reinsurance team.
