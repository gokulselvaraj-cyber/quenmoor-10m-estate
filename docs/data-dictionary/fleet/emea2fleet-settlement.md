# Emea2Fleet Settlement

Underwriting authority limits apply to the emea2fleet settlement; amounts above the limit go to a referral queue.
The nightly batch picks up open emea2fleet settlement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| fleet ref | str | 10 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| currency code | code | 3 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| net amount | dec | 15 |
| line count | int | 5 |

Owner: Operations team.
