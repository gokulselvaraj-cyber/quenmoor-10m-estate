# Emea1Storage Commission

Underwriting authority limits apply to the emea1storage commission; amounts above the limit go to a referral queue.
The emea1storage commission is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| storage ref | str | 10 |
| created by | str | 12 |
| broker ref | str | 14 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |

Owner: Underwriting team.
