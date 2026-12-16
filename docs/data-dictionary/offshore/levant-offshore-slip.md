# Levant Offshore Slip

Underwriting authority limits apply to the levant offshore slip; amounts above the limit go to a referral queue.
Every change to a levant offshore slip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| offshore ref | str | 16 |
| port of discharge | str | 5 |
| created by | str | 12 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| line count | int | 5 |

Owner: Operations team.
