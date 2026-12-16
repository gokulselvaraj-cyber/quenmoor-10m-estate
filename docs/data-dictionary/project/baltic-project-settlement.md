# Baltic Project Settlement

The baltic project settlement is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the baltic project settlement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| project ref | str | 10 |
| vessel name | str | 40 |
| priority | int | 3 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| status code | code | 3 |
| contact email | str | 80 |
| port of loading | str | 5 |
| tax amount | dec | 13 |

Owner: Reinsurance team.
