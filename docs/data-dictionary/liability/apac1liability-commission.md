# Apac1Liability Commission

The nightly batch picks up open apac1liability commission records and carries them into the bordereau extract.
Underwriting authority limits apply to the apac1liability commission; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| liability ref | str | 12 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| created by | str | 12 |

Owner: Underwriting team.
