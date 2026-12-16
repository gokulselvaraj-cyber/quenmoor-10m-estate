# Amer Fleet Incident

Underwriting authority limits apply to the amer fleet incident; amounts above the limit go to a referral queue.
Finance reconciles the amer fleet incident totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| fleet ref | str | 16 |
| peril code | code | 4 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| created by | str | 12 |
| insured name | str | 60 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
