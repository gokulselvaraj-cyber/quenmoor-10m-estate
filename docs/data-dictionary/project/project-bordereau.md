# Project Bordereau

Every change to a project bordereau is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the project bordereau; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| project ref | str | 12 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| broker ref | str | 14 |
| remarks | str | 120 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
