# Apac1Cargo Document

Underwriting authority limits apply to the apac1cargo document; amounts above the limit go to a referral queue.
The apac1cargo document is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| cargo ref | str | 10 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
