# Apac1Storage Payment

Every change to a apac1storage payment is written to the audit table with the user id and a timestamp.
Finance reconciles the apac1storage payment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| storage ref | str | 12 |
| port of discharge | str | 5 |
| created by | str | 12 |
| voyage ref | str | 16 |
| container count | int | 5 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| settlement date | date | 8 |

Owner: Claims team.
