# Emea2Project Clause

The nightly batch picks up open emea2project clause records and carries them into the bordereau extract.
Every change to a emea2project clause is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| project ref | str | 16 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| net amount | dec | 15 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| remarks | str | 120 |

Owner: Underwriting team.
