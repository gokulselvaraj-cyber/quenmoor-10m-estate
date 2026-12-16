# Emea2Storage Accumulation

The emea2storage accumulation is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea2storage accumulation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| storage ref | str | 12 |
| container count | int | 5 |
| remarks | str | 120 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| priority | int | 3 |
| reserve amount | dec | 15 |

Owner: Finance team.
