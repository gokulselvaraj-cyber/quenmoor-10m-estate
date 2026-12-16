# Emea2Storage Treaty

Underwriting authority limits apply to the emea2storage treaty; amounts above the limit go to a referral queue.
Every change to a emea2storage treaty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| storage ref | str | 10 |
| settlement date | date | 8 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| created by | str | 12 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| container count | int | 5 |

Owner: Operations team.
