# Apac1Project Certificate

Finance reconciles the apac1project certificate totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac1project certificate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| project ref | str | 16 |
| contact email | str | 80 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| treaty ref | str | 12 |
| currency code | code | 3 |

Owner: Claims team.
