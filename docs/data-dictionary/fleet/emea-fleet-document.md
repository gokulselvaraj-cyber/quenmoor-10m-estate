# Emea Fleet Document

Underwriting authority limits apply to the emea fleet document; amounts above the limit go to a referral queue.
Every change to a emea fleet document is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| fleet ref | str | 10 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| rate pct | dec | 7 |

Owner: Claims team.
