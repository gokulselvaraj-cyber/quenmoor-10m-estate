# Levant Offshore Endorsement

Underwriting authority limits apply to the levant offshore endorsement; amounts above the limit go to a referral queue.
Every change to a levant offshore endorsement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| offshore ref | str | 16 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |

Owner: Finance team.
