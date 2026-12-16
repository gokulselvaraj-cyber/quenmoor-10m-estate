# Nordic1Marine Tariff

Underwriting authority limits apply to the nordic1marine tariff; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic1marine tariff records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| marine ref | str | 16 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| quantity | int | 9 |
| insured name | str | 60 |
| country code | code | 2 |
| broker ref | str | 14 |

Owner: Operations team.
