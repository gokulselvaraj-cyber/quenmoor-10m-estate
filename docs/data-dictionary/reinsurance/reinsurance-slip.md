# Reinsurance Slip

Underwriting authority limits apply to the reinsurance slip; amounts above the limit go to a referral queue.
The reinsurance slip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| reinsurance ref | str | 16 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| cargo class | code | 4 |
| contact email | str | 80 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| container count | int | 5 |

Owner: Underwriting team.
