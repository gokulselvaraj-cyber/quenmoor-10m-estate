# Levant Hull Endorsement

Finance reconciles the levant hull endorsement totals against the ledger at the end of each period.
Underwriting authority limits apply to the levant hull endorsement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| hull ref | str | 12 |
| expiry date | date | 8 |
| country code | code | 2 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| contact email | str | 80 |
| line count | int | 5 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
