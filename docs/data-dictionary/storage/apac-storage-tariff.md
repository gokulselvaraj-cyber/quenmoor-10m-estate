# Apac Storage Tariff

Every change to a apac storage tariff is written to the audit table with the user id and a timestamp.
Every change to a apac storage tariff is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| storage ref | str | 10 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| broker ref | str | 14 |

Owner: Claims team.
