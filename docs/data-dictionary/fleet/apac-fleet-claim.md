# Apac Fleet Claim

Underwriting authority limits apply to the apac fleet claim; amounts above the limit go to a referral queue.
The apac fleet claim is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| fleet ref | str | 12 |
| voyage ref | str | 16 |
| status code | code | 3 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| created by | str | 12 |
| peril code | code | 4 |
| priority | int | 3 |
| line count | int | 5 |
| vessel name | str | 40 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |

Owner: Reinsurance team.
