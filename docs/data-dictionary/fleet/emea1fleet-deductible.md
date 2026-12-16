# Emea1Fleet Deductible

The nightly batch picks up open emea1fleet deductible records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea1fleet deductible; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| fleet ref | str | 16 |
| line count | int | 5 |
| effective date | date | 8 |
| created by | str | 12 |
| voyage ref | str | 16 |
| country code | code | 2 |
| net amount | dec | 15 |
| settlement date | date | 8 |
| contact email | str | 80 |
| container count | int | 5 |
| quantity | int | 9 |
| cargo class | code | 4 |

Owner: Finance team.
