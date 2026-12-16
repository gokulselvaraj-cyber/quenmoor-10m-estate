# Levant Offshore Surveyor

Underwriting authority limits apply to the levant offshore surveyor; amounts above the limit go to a referral queue.
Every change to a levant offshore surveyor is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| offshore ref | str | 16 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| peril code | code | 4 |
| container count | int | 5 |

Owner: Finance team.
