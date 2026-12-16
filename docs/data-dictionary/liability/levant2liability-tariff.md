# Levant2Liability Tariff

Every change to a levant2liability tariff is written to the audit table with the user id and a timestamp.
Finance reconciles the levant2liability tariff totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| liability ref | str | 12 |
| settlement date | date | 8 |
| contact email | str | 80 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| line count | int | 5 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
