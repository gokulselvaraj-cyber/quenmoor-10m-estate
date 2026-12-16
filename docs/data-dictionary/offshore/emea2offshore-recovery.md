# Emea2Offshore Recovery

Every change to a emea2offshore recovery is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea2offshore recovery; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| offshore ref | str | 16 |
| effective date | date | 8 |
| line count | int | 5 |
| contact email | str | 80 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |
| expiry date | date | 8 |

Owner: Finance team.
