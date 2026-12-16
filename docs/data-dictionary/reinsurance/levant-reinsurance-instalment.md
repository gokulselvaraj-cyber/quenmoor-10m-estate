# Levant Reinsurance Instalment

Underwriting authority limits apply to the levant reinsurance instalment; amounts above the limit go to a referral queue.
The levant reinsurance instalment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| reinsurance ref | str | 12 |
| container count | int | 5 |
| vessel name | str | 40 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| line count | int | 5 |
| sum insured | dec | 15 |
| broker ref | str | 14 |

Owner: Operations team.
