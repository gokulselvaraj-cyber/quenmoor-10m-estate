# Amer1Broker Container

Every change to a amer1broker container is written to the audit table with the user id and a timestamp.
Every change to a amer1broker container is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| broker ref | str | 16 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| tax amount | dec | 13 |
| cargo class | code | 4 |

Owner: Claims team.
