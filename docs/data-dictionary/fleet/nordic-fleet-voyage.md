# Nordic Fleet Voyage

Every change to a nordic fleet voyage is written to the audit table with the user id and a timestamp.
The nightly batch picks up open nordic fleet voyage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| fleet ref | str | 10 |
| vessel name | str | 40 |
| priority | int | 3 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |
| net amount | dec | 15 |
| country code | code | 2 |
| insured name | str | 60 |
| broker ref | str | 14 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |

Owner: Underwriting team.
