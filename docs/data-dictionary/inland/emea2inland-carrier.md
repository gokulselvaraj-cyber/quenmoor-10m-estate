# Emea2Inland Carrier

Underwriting authority limits apply to the emea2inland carrier; amounts above the limit go to a referral queue.
The emea2inland carrier is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| inland ref | str | 16 |
| container count | int | 5 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| line count | int | 5 |
| cargo class | code | 4 |
| peril code | code | 4 |

Owner: Reinsurance team.
