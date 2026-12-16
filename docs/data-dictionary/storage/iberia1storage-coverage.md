# Iberia1Storage Coverage

Underwriting authority limits apply to the iberia1storage coverage; amounts above the limit go to a referral queue.
The nightly batch picks up open iberia1storage coverage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| storage ref | str | 10 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| priority | int | 3 |
| effective date | date | 8 |
| created by | str | 12 |

Owner: Operations team.
