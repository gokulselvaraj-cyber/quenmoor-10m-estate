# Amer Reinsurance Manifest

Finance reconciles the amer reinsurance manifest totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer reinsurance manifest; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| reinsurance ref | str | 10 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| country code | code | 2 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |

Owner: Finance team.
