# Emea1Reinsurance Surveyor

The emea1reinsurance surveyor is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea1reinsurance surveyor; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| reinsurance ref | str | 16 |
| effective date | date | 8 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
