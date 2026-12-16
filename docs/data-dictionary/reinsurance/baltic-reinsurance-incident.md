# Baltic Reinsurance Incident

Underwriting authority limits apply to the baltic reinsurance incident; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic reinsurance incident records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| reinsurance ref | str | 10 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| status code | code | 3 |
| cargo class | code | 4 |
| container count | int | 5 |
| voyage ref | str | 16 |

Owner: Underwriting team.
