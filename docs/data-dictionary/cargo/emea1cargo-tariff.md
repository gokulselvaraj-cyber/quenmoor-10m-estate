# Emea1Cargo Tariff

Underwriting authority limits apply to the emea1cargo tariff; amounts above the limit go to a referral queue.
Finance reconciles the emea1cargo tariff totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| cargo ref | str | 16 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| priority | int | 3 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| container count | int | 5 |
| effective date | date | 8 |

Owner: Underwriting team.
