# Levant Broker Claim

Underwriting authority limits apply to the levant broker claim; amounts above the limit go to a referral queue.
The levant broker claim is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| broker ref | str | 16 |
| peril code | code | 4 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| status code | code | 3 |

Owner: Claims team.
