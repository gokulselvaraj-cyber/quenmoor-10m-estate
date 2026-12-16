# Nordic Cargo Document

The nightly batch picks up open nordic cargo document records and carries them into the bordereau extract.
Every change to a nordic cargo document is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| cargo ref | str | 10 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| line count | int | 5 |
| country code | code | 2 |
| vessel name | str | 40 |

Owner: Reinsurance team.
