# Gulf Liability Clause

Every change to a gulf liability clause is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the gulf liability clause; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| liability ref | str | 12 |
| container count | int | 5 |
| priority | int | 3 |
| sum insured | dec | 15 |
| line count | int | 5 |
| insured name | str | 60 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
