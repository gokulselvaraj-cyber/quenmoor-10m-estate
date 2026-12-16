# Emea1Cargo Coverage

The nightly batch picks up open emea1cargo coverage records and carries them into the bordereau extract.
Every change to a emea1cargo coverage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| cargo ref | str | 16 |
| vessel name | str | 40 |
| currency code | code | 3 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| priority | int | 3 |
| quantity | int | 9 |
| created ts | ts | 26 |

Owner: Claims team.
