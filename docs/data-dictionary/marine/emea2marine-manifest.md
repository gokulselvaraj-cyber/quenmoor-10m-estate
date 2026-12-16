# Emea2Marine Manifest

Underwriting authority limits apply to the emea2marine manifest; amounts above the limit go to a referral queue.
Finance reconciles the emea2marine manifest totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| marine ref | str | 16 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| insured name | str | 60 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |

Owner: Finance team.
