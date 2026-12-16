# Levant2Inland Tariff

Underwriting authority limits apply to the levant2inland tariff; amounts above the limit go to a referral queue.
Finance reconciles the levant2inland tariff totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| inland ref | str | 12 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| priority | int | 3 |
| gross amount | dec | 15 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |

Owner: Claims team.
