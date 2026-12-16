# Levant2Liability Surveyor

Underwriting authority limits apply to the levant2liability surveyor; amounts above the limit go to a referral queue.
The levant2liability surveyor is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| liability ref | str | 10 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| created ts | ts | 26 |

Owner: Underwriting team.
