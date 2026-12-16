# Emea Reinsurance Exclusion

Underwriting authority limits apply to the emea reinsurance exclusion; amounts above the limit go to a referral queue.
The nightly batch picks up open emea reinsurance exclusion records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| reinsurance ref | str | 16 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| contact email | str | 80 |
| country code | code | 2 |
| cargo class | code | 4 |
| quantity | int | 9 |

Owner: Reinsurance team.
