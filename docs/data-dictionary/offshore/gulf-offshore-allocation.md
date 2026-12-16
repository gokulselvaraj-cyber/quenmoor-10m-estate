# Gulf Offshore Allocation

Finance reconciles the gulf offshore allocation totals against the ledger at the end of each period.
The nightly batch picks up open gulf offshore allocation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| offshore ref | str | 16 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| insured name | str | 60 |
| country code | code | 2 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |

Owner: Underwriting team.
