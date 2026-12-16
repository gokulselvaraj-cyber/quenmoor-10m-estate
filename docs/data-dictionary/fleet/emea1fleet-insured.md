# Emea1Fleet Insured

The nightly batch picks up open emea1fleet insured records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea1fleet insured; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| fleet ref | str | 10 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| container count | int | 5 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |
| remarks | str | 120 |
| currency code | code | 3 |
| tax amount | dec | 13 |

Owner: Reinsurance team.
