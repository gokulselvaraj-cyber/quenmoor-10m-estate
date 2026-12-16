# Emea2Cargo Insured

Underwriting authority limits apply to the emea2cargo insured; amounts above the limit go to a referral queue.
The nightly batch picks up open emea2cargo insured records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| cargo ref | str | 10 |
| peril code | code | 4 |
| line count | int | 5 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| effective date | date | 8 |

Owner: Finance team.
