# Gulf1Project Excess

Underwriting authority limits apply to the gulf1project excess; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf1project excess records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| project ref | str | 12 |
| currency code | code | 3 |
| effective date | date | 8 |
| status code | code | 3 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| priority | int | 3 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
