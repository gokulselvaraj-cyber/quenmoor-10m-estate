# Apac Liability Tariff

Finance reconciles the apac liability tariff totals against the ledger at the end of each period.
Every change to a apac liability tariff is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| liability ref | str | 12 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| country code | code | 2 |
| container count | int | 5 |
| priority | int | 3 |
| expiry date | date | 8 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| created ts | ts | 26 |

Owner: Reinsurance team.
