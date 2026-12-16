# Baltic Offshore Carrier

The nightly batch picks up open baltic offshore carrier records and carries them into the bordereau extract.
Underwriting authority limits apply to the baltic offshore carrier; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| offshore ref | str | 16 |
| insured name | str | 60 |
| effective date | date | 8 |
| priority | int | 3 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| rate pct | dec | 7 |

Owner: Operations team.
