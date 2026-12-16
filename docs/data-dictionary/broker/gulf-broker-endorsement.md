# Gulf Broker Endorsement

Finance reconciles the gulf broker endorsement totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf broker endorsement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| broker ref | str | 12 |
| effective date | date | 8 |
| priority | int | 3 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| vessel name | str | 40 |
| remarks | str | 120 |

Owner: Operations team.
