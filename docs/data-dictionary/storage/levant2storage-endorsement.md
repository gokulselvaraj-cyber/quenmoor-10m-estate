# Levant2Storage Endorsement

The levant2storage endorsement is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a levant2storage endorsement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| storage ref | str | 12 |
| priority | int | 3 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |

Owner: Claims team.
