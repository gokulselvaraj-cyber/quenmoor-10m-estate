# Apac1Offshore Warranty

The apac1offshore warranty is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the apac1offshore warranty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| offshore ref | str | 12 |
| priority | int | 3 |
| gross amount | dec | 15 |
| line count | int | 5 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| country code | code | 2 |
| broker ref | str | 14 |
| remarks | str | 120 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
