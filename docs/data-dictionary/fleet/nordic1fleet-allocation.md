# Nordic1Fleet Allocation

The nightly batch picks up open nordic1fleet allocation records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic1fleet allocation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| fleet ref | str | 12 |
| broker ref | str | 14 |
| country code | code | 2 |
| quantity | int | 9 |
| insured name | str | 60 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| remarks | str | 120 |
| reserve amount | dec | 15 |

Owner: Finance team.
