# Levant Cargo Tariff

Finance reconciles the levant cargo tariff totals against the ledger at the end of each period.
Underwriting authority limits apply to the levant cargo tariff; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| cargo ref | str | 10 |
| priority | int | 3 |
| peril code | code | 4 |
| port of loading | str | 5 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| line count | int | 5 |
| treaty ref | str | 12 |
| country code | code | 2 |

Owner: Operations team.
