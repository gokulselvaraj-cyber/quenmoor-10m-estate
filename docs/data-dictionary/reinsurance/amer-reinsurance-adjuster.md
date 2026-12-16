# Amer Reinsurance Adjuster

Underwriting authority limits apply to the amer reinsurance adjuster; amounts above the limit go to a referral queue.
The amer reinsurance adjuster is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| reinsurance ref | str | 12 |
| voyage ref | str | 16 |
| broker ref | str | 14 |
| container count | int | 5 |
| quantity | int | 9 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| net amount | dec | 15 |

Owner: Reinsurance team.
