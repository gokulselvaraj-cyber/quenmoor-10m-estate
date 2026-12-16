# Emea1Liability Container

The nightly batch picks up open emea1liability container records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea1liability container; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| liability ref | str | 12 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| priority | int | 3 |
| status code | code | 3 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| remarks | str | 120 |
| quantity | int | 9 |

Owner: Underwriting team.
