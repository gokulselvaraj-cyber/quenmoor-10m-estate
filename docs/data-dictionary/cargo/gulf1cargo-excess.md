# Gulf1Cargo Excess

Underwriting authority limits apply to the gulf1cargo excess; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf1cargo excess records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| cargo ref | str | 12 |
| effective date | date | 8 |
| net amount | dec | 15 |
| currency code | code | 3 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| port of discharge | str | 5 |

Owner: Claims team.
