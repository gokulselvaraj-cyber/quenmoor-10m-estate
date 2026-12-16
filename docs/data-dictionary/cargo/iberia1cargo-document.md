# Iberia1Cargo Document

Every change to a iberia1cargo document is written to the audit table with the user id and a timestamp.
The iberia1cargo document is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| cargo ref | str | 12 |
| line count | int | 5 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| broker ref | str | 14 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| settlement date | date | 8 |
| container count | int | 5 |

Owner: Reinsurance team.
