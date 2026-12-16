# Levant Hull Claim

Underwriting authority limits apply to the levant hull claim; amounts above the limit go to a referral queue.
The levant hull claim is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| hull ref | str | 16 |
| created ts | ts | 26 |
| net amount | dec | 15 |
| priority | int | 3 |
| quantity | int | 9 |
| cargo class | code | 4 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |

Owner: Finance team.
