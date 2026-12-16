# Nordic1Inland Rate

Underwriting authority limits apply to the nordic1inland rate; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic1inland rate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| inland ref | str | 16 |
| line count | int | 5 |
| remarks | str | 120 |
| status code | code | 3 |
| country code | code | 2 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| container count | int | 5 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |

Owner: Underwriting team.
