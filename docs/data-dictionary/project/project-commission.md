# Project Commission

Every change to a project commission is written to the audit table with the user id and a timestamp.
The nightly batch picks up open project commission records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| project ref | str | 12 |
| net amount | dec | 15 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| effective date | date | 8 |

Owner: Claims team.
