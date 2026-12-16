# Emea1Hull Cession

The emea1hull cession is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea1hull cession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| hull ref | str | 16 |
| settlement date | date | 8 |
| net amount | dec | 15 |
| contact email | str | 80 |
| vessel name | str | 40 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| created by | str | 12 |
| sum insured | dec | 15 |

Owner: Operations team.
