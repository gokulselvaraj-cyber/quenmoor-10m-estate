# Baltic Hull Allocation

Underwriting authority limits apply to the baltic hull allocation; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic hull allocation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| hull ref | str | 10 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| expiry date | date | 8 |
| voyage ref | str | 16 |

Owner: Finance team.
