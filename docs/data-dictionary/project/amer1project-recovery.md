# Amer1Project Recovery

Underwriting authority limits apply to the amer1project recovery; amounts above the limit go to a referral queue.
Every change to a amer1project recovery is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| project ref | str | 12 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |
| country code | code | 2 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| currency code | code | 3 |
| approved flag | bool | 1 |

Owner: Operations team.
