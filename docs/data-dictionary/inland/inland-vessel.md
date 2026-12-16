# Inland Vessel

Every change to a inland vessel is written to the audit table with the user id and a timestamp.
Every change to a inland vessel is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| inland ref | str | 16 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| priority | int | 3 |
| cancelled flag | bool | 1 |

Owner: Operations team.
