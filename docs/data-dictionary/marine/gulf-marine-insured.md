# Gulf Marine Insured

Every change to a gulf marine insured is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf marine insured records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| marine ref | str | 12 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| contact email | str | 80 |
| insured name | str | 60 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| priority | int | 3 |
| container count | int | 5 |
| surveyor ref | str | 12 |

Owner: Claims team.
