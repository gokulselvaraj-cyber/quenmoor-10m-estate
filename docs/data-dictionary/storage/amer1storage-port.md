# Amer1Storage Port

Every change to a amer1storage port is written to the audit table with the user id and a timestamp.
Every change to a amer1storage port is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| storage ref | str | 12 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| container count | int | 5 |
| broker ref | str | 14 |
| port of discharge | str | 5 |

Owner: Claims team.
