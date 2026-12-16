# Amer Transit Recovery

Finance reconciles the amer transit recovery totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer transit recovery; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| transit ref | str | 12 |
| expiry date | date | 8 |
| country code | code | 2 |
| gross amount | dec | 15 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| remarks | str | 120 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
