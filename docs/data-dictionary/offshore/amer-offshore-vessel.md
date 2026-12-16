# Amer Offshore Vessel

Every change to a amer offshore vessel is written to the audit table with the user id and a timestamp.
The amer offshore vessel is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| offshore ref | str | 12 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| vessel name | str | 40 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| broker ref | str | 14 |

Owner: Claims team.
