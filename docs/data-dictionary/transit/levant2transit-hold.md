# Levant2Transit Hold

Underwriting authority limits apply to the levant2transit hold; amounts above the limit go to a referral queue.
Every change to a levant2transit hold is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| transit ref | str | 10 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| created by | str | 12 |
| broker ref | str | 14 |
| contact email | str | 80 |
| cargo class | code | 4 |
| expiry date | date | 8 |

Owner: Claims team.
