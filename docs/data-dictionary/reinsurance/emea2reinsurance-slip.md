# Emea2Reinsurance Slip

The emea2reinsurance slip is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea2reinsurance slip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| reinsurance ref | str | 12 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| priority | int | 3 |
| line count | int | 5 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| created ts | ts | 26 |

Owner: Claims team.
