# Amer Offshore Insured

Every change to a amer offshore insured is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer offshore insured records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| offshore ref | str | 10 |
| status code | code | 3 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| insured name | str | 60 |
| created by | str | 12 |
| line count | int | 5 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| priority | int | 3 |

Owner: Underwriting team.
