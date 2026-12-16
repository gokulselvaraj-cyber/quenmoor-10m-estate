# Emea1Inland Warranty

Underwriting authority limits apply to the emea1inland warranty; amounts above the limit go to a referral queue.
Every change to a emea1inland warranty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| inland ref | str | 12 |
| port of loading | str | 5 |
| remarks | str | 120 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| priority | int | 3 |
| container count | int | 5 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| settlement date | date | 8 |

Owner: Operations team.
