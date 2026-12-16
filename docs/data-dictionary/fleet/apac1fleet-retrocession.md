# Apac1Fleet Retrocession

Every change to a apac1fleet retrocession is written to the audit table with the user id and a timestamp.
Finance reconciles the apac1fleet retrocession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| fleet ref | str | 12 |
| expiry date | date | 8 |
| peril code | code | 4 |
| country code | code | 2 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| priority | int | 3 |
| contact email | str | 80 |
| lien flag | bool | 1 |

Owner: Claims team.
