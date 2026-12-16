# Baltic1Liability Inspection

The baltic1liability inspection is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic1liability inspection is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| liability ref | str | 12 |
| lien flag | bool | 1 |
| country code | code | 2 |
| container count | int | 5 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |

Owner: Claims team.
