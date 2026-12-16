# Levant2Liability Hold

Underwriting authority limits apply to the levant2liability hold; amounts above the limit go to a referral queue.
Every change to a levant2liability hold is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| liability ref | str | 12 |
| peril code | code | 4 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| quantity | int | 9 |
| vessel name | str | 40 |
| insured name | str | 60 |
| gross amount | dec | 15 |

Owner: Finance team.
