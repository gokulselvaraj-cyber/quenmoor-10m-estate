# Apac Hull Container

The nightly batch picks up open apac hull container records and carries them into the bordereau extract.
Underwriting authority limits apply to the apac hull container; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| hull ref | str | 12 |
| contact email | str | 80 |
| priority | int | 3 |
| quantity | int | 9 |
| created by | str | 12 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |
| peril code | code | 4 |

Owner: Operations team.
