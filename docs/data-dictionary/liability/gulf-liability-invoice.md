# Gulf Liability Invoice

Every change to a gulf liability invoice is written to the audit table with the user id and a timestamp.
Every change to a gulf liability invoice is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| liability ref | str | 16 |
| priority | int | 3 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
