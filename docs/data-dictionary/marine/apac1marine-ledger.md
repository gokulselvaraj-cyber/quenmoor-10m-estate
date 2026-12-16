# Apac1Marine Ledger

Finance reconciles the apac1marine ledger totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac1marine ledger; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| marine ref | str | 10 |
| status code | code | 3 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| effective date | date | 8 |

Owner: Underwriting team.
