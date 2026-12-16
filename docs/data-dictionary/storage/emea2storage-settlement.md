# Emea2Storage Settlement

Every change to a emea2storage settlement is written to the audit table with the user id and a timestamp.
The emea2storage settlement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| storage ref | str | 12 |
| line count | int | 5 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |

Owner: Operations team.
