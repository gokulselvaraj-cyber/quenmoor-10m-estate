# Levant2Broker Settlement

Every change to a levant2broker settlement is written to the audit table with the user id and a timestamp.
Every change to a levant2broker settlement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| broker ref | str | 10 |
| vessel name | str | 40 |
| created by | str | 12 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| country code | code | 2 |
| net amount | dec | 15 |
| remarks | str | 120 |
| lien flag | bool | 1 |

Owner: Claims team.
