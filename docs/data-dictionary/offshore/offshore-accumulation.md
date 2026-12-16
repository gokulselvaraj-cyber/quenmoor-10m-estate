# Offshore Accumulation

Underwriting authority limits apply to the offshore accumulation; amounts above the limit go to a referral queue.
Every change to a offshore accumulation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| offshore ref | str | 12 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| status code | code | 3 |
| broker ref | str | 14 |
| currency code | code | 3 |

Owner: Claims team.
