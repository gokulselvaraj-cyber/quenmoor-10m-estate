# Emea1Project Commission

The nightly batch picks up open emea1project commission records and carries them into the bordereau extract.
Every change to a emea1project commission is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| project ref | str | 16 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| line count | int | 5 |
| peril code | code | 4 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |

Owner: Finance team.
