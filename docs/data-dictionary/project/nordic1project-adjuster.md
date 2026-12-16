# Nordic1Project Adjuster

Every change to a nordic1project adjuster is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic1project adjuster; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| project ref | str | 16 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |
| country code | code | 2 |
| contact email | str | 80 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
