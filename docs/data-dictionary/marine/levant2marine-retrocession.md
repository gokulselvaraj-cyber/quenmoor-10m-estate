# Levant2Marine Retrocession

Every change to a levant2marine retrocession is written to the audit table with the user id and a timestamp.
Finance reconciles the levant2marine retrocession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| marine ref | str | 10 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| line count | int | 5 |
| port of loading | str | 5 |
| priority | int | 3 |

Owner: Finance team.
