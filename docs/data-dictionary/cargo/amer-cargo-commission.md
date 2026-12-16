# Amer Cargo Commission

Every change to a amer cargo commission is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer cargo commission records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| cargo ref | str | 10 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| treaty ref | str | 12 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |

Owner: Operations team.
