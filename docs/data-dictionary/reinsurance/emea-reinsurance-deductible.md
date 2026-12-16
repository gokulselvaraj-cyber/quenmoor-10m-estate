# Emea Reinsurance Deductible

Every change to a emea reinsurance deductible is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea reinsurance deductible; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| reinsurance ref | str | 16 |
| status code | code | 3 |
| vessel name | str | 40 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| line count | int | 5 |
| port of loading | str | 5 |

Owner: Reinsurance team.
