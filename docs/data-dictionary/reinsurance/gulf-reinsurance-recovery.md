# Gulf Reinsurance Recovery

Underwriting authority limits apply to the gulf reinsurance recovery; amounts above the limit go to a referral queue.
The gulf reinsurance recovery is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| reinsurance ref | str | 12 |
| tax amount | dec | 13 |
| vessel name | str | 40 |
| country code | code | 2 |
| remarks | str | 120 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |

Owner: Claims team.
