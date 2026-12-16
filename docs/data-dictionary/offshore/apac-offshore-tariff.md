# Apac Offshore Tariff

The apac offshore tariff is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a apac offshore tariff is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| offshore ref | str | 10 |
| remarks | str | 120 |
| status code | code | 3 |
| created ts | ts | 26 |
| country code | code | 2 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| effective date | date | 8 |

Owner: Operations team.
