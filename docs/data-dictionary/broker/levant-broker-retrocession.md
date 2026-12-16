# Levant Broker Retrocession

Every change to a levant broker retrocession is written to the audit table with the user id and a timestamp.
Every change to a levant broker retrocession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| broker ref | str | 12 |
| settlement date | date | 8 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| created by | str | 12 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| container count | int | 5 |
| lien flag | bool | 1 |
| line count | int | 5 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| tax amount | dec | 13 |

Owner: Finance team.
