# Baltic1Marine Document

The baltic1marine document is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the baltic1marine document; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| marine ref | str | 10 |
| priority | int | 3 |
| insured name | str | 60 |
| created by | str | 12 |
| status code | code | 3 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| settlement date | date | 8 |

Owner: Reinsurance team.
