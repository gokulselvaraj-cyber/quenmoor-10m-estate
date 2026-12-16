# Emea2Inland Surveyor

The emea2inland surveyor is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea2inland surveyor; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| inland ref | str | 12 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| container count | int | 5 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
