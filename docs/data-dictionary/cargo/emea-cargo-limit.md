# Emea Cargo Limit

Underwriting authority limits apply to the emea cargo limit; amounts above the limit go to a referral queue.
The nightly batch picks up open emea cargo limit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| cargo ref | str | 12 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |

Owner: Finance team.
