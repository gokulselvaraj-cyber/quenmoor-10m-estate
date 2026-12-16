# Amer1Liability Cession

Every change to a amer1liability cession is written to the audit table with the user id and a timestamp.
Every change to a amer1liability cession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| liability ref | str | 12 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| currency code | code | 3 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| expiry date | date | 8 |
| quantity | int | 9 |

Owner: Claims team.
