# Levant Cargo Condition

Underwriting authority limits apply to the levant cargo condition; amounts above the limit go to a referral queue.
Every change to a levant cargo condition is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| cargo ref | str | 10 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| created by | str | 12 |
| insured name | str | 60 |
| country code | code | 2 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |

Owner: Claims team.
