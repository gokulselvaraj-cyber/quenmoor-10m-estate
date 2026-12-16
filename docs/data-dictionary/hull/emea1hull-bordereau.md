# Emea1Hull Bordereau

Underwriting authority limits apply to the emea1hull bordereau; amounts above the limit go to a referral queue.
The emea1hull bordereau is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| hull ref | str | 10 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| priority | int | 3 |
| insured name | str | 60 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |

Owner: Finance team.
