# Emea1Storage Instalment

Finance reconciles the emea1storage instalment totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea1storage instalment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| storage ref | str | 12 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| priority | int | 3 |
| net amount | dec | 15 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| line count | int | 5 |

Owner: Underwriting team.
