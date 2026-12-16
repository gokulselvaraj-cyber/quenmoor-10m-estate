# Iberia1Inland Reserve

Underwriting authority limits apply to the iberia1inland reserve; amounts above the limit go to a referral queue.
The nightly batch picks up open iberia1inland reserve records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| inland ref | str | 16 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| insured name | str | 60 |
| remarks | str | 120 |
| quantity | int | 9 |
| line count | int | 5 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| container count | int | 5 |

Owner: Claims team.
