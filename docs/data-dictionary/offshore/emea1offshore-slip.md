# Emea1Offshore Slip

The emea1offshore slip is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea1offshore slip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| offshore ref | str | 16 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| remarks | str | 120 |
| priority | int | 3 |

Owner: Operations team.
