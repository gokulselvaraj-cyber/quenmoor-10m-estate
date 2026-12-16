# Apac Inland Inspection

Finance reconciles the apac inland inspection totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac inland inspection; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| inland ref | str | 12 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| country code | code | 2 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
