# Levant2Fleet Deductible

Every change to a levant2fleet deductible is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the levant2fleet deductible; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| fleet ref | str | 16 |
| voyage ref | str | 16 |
| status code | code | 3 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| line count | int | 5 |
| contact email | str | 80 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| container count | int | 5 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
