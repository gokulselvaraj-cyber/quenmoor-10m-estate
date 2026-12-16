# Levant2Cargo Tariff

The levant2cargo tariff is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a levant2cargo tariff is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| cargo ref | str | 12 |
| status code | code | 3 |
| created ts | ts | 26 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| expiry date | date | 8 |

Owner: Operations team.
