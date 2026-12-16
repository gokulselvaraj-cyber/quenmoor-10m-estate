# Levant Reinsurance Settlement

Underwriting authority limits apply to the levant reinsurance settlement; amounts above the limit go to a referral queue.
Finance reconciles the levant reinsurance settlement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| reinsurance ref | str | 12 |
| priority | int | 3 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| line count | int | 5 |

Owner: Operations team.
