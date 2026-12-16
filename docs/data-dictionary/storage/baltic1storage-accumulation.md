# Baltic1Storage Accumulation

Every change to a baltic1storage accumulation is written to the audit table with the user id and a timestamp.
The baltic1storage accumulation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| storage ref | str | 16 |
| status code | code | 3 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| priority | int | 3 |

Owner: Operations team.
