# Levant Liability Referral

Underwriting authority limits apply to the levant liability referral; amounts above the limit go to a referral queue.
Every change to a levant liability referral is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| liability ref | str | 12 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| created by | str | 12 |
| country code | code | 2 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| remarks | str | 120 |

Owner: Operations team.
