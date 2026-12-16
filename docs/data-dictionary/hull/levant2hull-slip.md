# Levant2Hull Slip

Every change to a levant2hull slip is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the levant2hull slip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| hull ref | str | 10 |
| currency code | code | 3 |
| priority | int | 3 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| created ts | ts | 26 |
| contact email | str | 80 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| broker ref | str | 14 |

Owner: Operations team.
