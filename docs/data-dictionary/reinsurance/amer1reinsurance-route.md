# Amer1Reinsurance Route

Underwriting authority limits apply to the amer1reinsurance route; amounts above the limit go to a referral queue.
The nightly batch picks up open amer1reinsurance route records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| reinsurance ref | str | 10 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| vessel name | str | 40 |
| remarks | str | 120 |

Owner: Claims team.
