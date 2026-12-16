# Nordic Fleet Clause

Every change to a nordic fleet clause is written to the audit table with the user id and a timestamp.
The nightly batch picks up open nordic fleet clause records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| fleet ref | str | 10 |
| quantity | int | 9 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| broker ref | str | 14 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| remarks | str | 120 |
| line count | int | 5 |
| net amount | dec | 15 |

Owner: Claims team.
