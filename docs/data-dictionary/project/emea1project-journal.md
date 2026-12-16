# Emea1Project Journal

Underwriting authority limits apply to the emea1project journal; amounts above the limit go to a referral queue.
Finance reconciles the emea1project journal totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| project ref | str | 16 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| vessel name | str | 40 |
| sum insured | dec | 15 |

Owner: Reinsurance team.
