# Apac Project Container

Underwriting authority limits apply to the apac project container; amounts above the limit go to a referral queue.
Finance reconciles the apac project container totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| project ref | str | 12 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| created by | str | 12 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |

Owner: Operations team.
