# Baltic Reinsurance Allocation

The nightly batch picks up open baltic reinsurance allocation records and carries them into the bordereau extract.
Underwriting authority limits apply to the baltic reinsurance allocation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| reinsurance ref | str | 10 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| sum insured | dec | 15 |
| priority | int | 3 |
| expiry date | date | 8 |
| country code | code | 2 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| insured name | str | 60 |

Owner: Operations team.
