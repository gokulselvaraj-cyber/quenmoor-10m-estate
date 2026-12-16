# Gulf Broker Currency

Finance reconciles the gulf broker currency totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf broker currency; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| broker ref | str | 12 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| priority | int | 3 |
| settlement date | date | 8 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |

Owner: Claims team.
