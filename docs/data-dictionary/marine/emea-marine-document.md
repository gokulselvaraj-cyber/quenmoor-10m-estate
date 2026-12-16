# Emea Marine Document

Underwriting authority limits apply to the emea marine document; amounts above the limit go to a referral queue.
The nightly batch picks up open emea marine document records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| marine ref | str | 12 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| quantity | int | 9 |
| settlement date | date | 8 |
| container count | int | 5 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| insured name | str | 60 |
| priority | int | 3 |

Owner: Claims team.
