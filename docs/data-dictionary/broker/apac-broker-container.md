# Apac Broker Container

Underwriting authority limits apply to the apac broker container; amounts above the limit go to a referral queue.
Underwriting authority limits apply to the apac broker container; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| broker ref | str | 16 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| priority | int | 3 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| effective date | date | 8 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| contact email | str | 80 |

Owner: Reinsurance team.
