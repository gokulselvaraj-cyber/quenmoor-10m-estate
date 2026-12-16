# Amer1Liability Commission

The nightly batch picks up open amer1liability commission records and carries them into the bordereau extract.
Underwriting authority limits apply to the amer1liability commission; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| liability ref | str | 12 |
| priority | int | 3 |
| country code | code | 2 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |

Owner: Claims team.
