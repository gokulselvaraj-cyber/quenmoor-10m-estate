# Apac1Fleet Quote

Every change to a apac1fleet quote is written to the audit table with the user id and a timestamp.
The nightly batch picks up open apac1fleet quote records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| fleet ref | str | 12 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| broker ref | str | 14 |

Owner: Underwriting team.
