# Amer Hull Tariff

Every change to a amer hull tariff is written to the audit table with the user id and a timestamp.
Every change to a amer hull tariff is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| hull ref | str | 12 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |

Owner: Operations team.
