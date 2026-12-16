# Nordic Marine Accumulation

The nordic marine accumulation is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic marine accumulation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| marine ref | str | 16 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| line count | int | 5 |
| insured name | str | 60 |
| priority | int | 3 |
| country code | code | 2 |
| status code | code | 3 |
| effective date | date | 8 |
| port of loading | str | 5 |
| treaty ref | str | 12 |

Owner: Underwriting team.
