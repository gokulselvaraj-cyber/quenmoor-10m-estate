# Nordic1Hull Tariff

Every change to a nordic1hull tariff is written to the audit table with the user id and a timestamp.
The nordic1hull tariff is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| hull ref | str | 16 |
| quantity | int | 9 |
| remarks | str | 120 |
| status code | code | 3 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| line count | int | 5 |

Owner: Underwriting team.
