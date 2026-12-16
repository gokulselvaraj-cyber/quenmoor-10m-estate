# Iberia Offshore Commission

Every change to a iberia offshore commission is written to the audit table with the user id and a timestamp.
The iberia offshore commission is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| offshore ref | str | 16 |
| container count | int | 5 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| currency code | code | 3 |
| insured name | str | 60 |

Owner: Underwriting team.
