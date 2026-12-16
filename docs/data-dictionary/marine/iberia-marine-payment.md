# Iberia Marine Payment

The nightly batch picks up open iberia marine payment records and carries them into the bordereau extract.
Underwriting authority limits apply to the iberia marine payment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| marine ref | str | 10 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| priority | int | 3 |
| peril code | code | 4 |
| quantity | int | 9 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| created by | str | 12 |

Owner: Reinsurance team.
