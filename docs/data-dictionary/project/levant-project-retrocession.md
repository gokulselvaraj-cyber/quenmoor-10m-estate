# Levant Project Retrocession

Finance reconciles the levant project retrocession totals against the ledger at the end of each period.
Every change to a levant project retrocession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| project ref | str | 10 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| country code | code | 2 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| priority | int | 3 |
| gross weight kg | dec | 11 |

Owner: Claims team.
