# Emea1Marine Payment

The nightly batch picks up open emea1marine payment records and carries them into the bordereau extract.
The nightly batch picks up open emea1marine payment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| marine ref | str | 16 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| remarks | str | 120 |
| created ts | ts | 26 |

Owner: Operations team.
