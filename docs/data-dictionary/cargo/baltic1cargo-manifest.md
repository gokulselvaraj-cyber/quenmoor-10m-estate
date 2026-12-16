# Baltic1Cargo Manifest

Underwriting authority limits apply to the baltic1cargo manifest; amounts above the limit go to a referral queue.
Finance reconciles the baltic1cargo manifest totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| cargo ref | str | 12 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| remarks | str | 120 |
| line count | int | 5 |
| lien flag | bool | 1 |

Owner: Operations team.
