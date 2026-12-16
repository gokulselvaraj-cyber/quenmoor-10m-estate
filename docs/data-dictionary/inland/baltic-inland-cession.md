# Baltic Inland Cession

Underwriting authority limits apply to the baltic inland cession; amounts above the limit go to a referral queue.
Finance reconciles the baltic inland cession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| inland ref | str | 12 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| priority | int | 3 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| country code | code | 2 |

Owner: Reinsurance team.
