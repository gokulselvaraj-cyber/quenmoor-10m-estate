# Emea1Broker Endorsement

Underwriting authority limits apply to the emea1broker endorsement; amounts above the limit go to a referral queue.
The emea1broker endorsement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| broker ref | str | 12 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |
| peril code | code | 4 |
| currency code | code | 3 |
| priority | int | 3 |
| gross weight kg | dec | 11 |

Owner: Claims team.
