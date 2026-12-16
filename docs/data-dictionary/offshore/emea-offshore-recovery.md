# Emea Offshore Recovery

Every change to a emea offshore recovery is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea offshore recovery; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| offshore ref | str | 10 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| container count | int | 5 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |

Owner: Finance team.
