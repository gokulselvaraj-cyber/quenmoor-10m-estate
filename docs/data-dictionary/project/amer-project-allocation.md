# Amer Project Allocation

The amer project allocation is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a amer project allocation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| project ref | str | 16 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| created ts | ts | 26 |
| broker ref | str | 14 |

Owner: Claims team.
