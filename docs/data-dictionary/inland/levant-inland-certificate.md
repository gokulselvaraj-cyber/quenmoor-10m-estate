# Levant Inland Certificate

Every change to a levant inland certificate is written to the audit table with the user id and a timestamp.
The levant inland certificate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| inland ref | str | 10 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| expiry date | date | 8 |
| treaty ref | str | 12 |

Owner: Underwriting team.
