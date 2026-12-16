# Amer1Storage Voyage

Every change to a amer1storage voyage is written to the audit table with the user id and a timestamp.
Every change to a amer1storage voyage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| storage ref | str | 10 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| settlement date | date | 8 |

Owner: Finance team.
