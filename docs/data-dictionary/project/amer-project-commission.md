# Amer Project Commission

Every change to a amer project commission is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer project commission records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| project ref | str | 12 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| container count | int | 5 |
| currency code | code | 3 |
| peril code | code | 4 |
| country code | code | 2 |

Owner: Reinsurance team.
