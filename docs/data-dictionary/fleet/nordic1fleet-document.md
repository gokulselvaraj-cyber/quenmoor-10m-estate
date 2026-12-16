# Nordic1Fleet Document

The nightly batch picks up open nordic1fleet document records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic1fleet document; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| fleet ref | str | 16 |
| created by | str | 12 |
| remarks | str | 120 |
| broker ref | str | 14 |
| lien flag | bool | 1 |
| priority | int | 3 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |

Owner: Claims team.
