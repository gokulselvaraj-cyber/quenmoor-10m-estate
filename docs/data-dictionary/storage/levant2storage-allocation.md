# Levant2Storage Allocation

The nightly batch picks up open levant2storage allocation records and carries them into the bordereau extract.
Finance reconciles the levant2storage allocation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| storage ref | str | 10 |
| peril code | code | 4 |
| net amount | dec | 15 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| container count | int | 5 |

Owner: Claims team.
