# Emea Marine Rate

Underwriting authority limits apply to the emea marine rate; amounts above the limit go to a referral queue.
Finance reconciles the emea marine rate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| marine ref | str | 16 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| insured name | str | 60 |
| remarks | str | 120 |
| currency code | code | 3 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |

Owner: Reinsurance team.
