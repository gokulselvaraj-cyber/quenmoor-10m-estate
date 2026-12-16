# Amer Project Depot

Underwriting authority limits apply to the amer project depot; amounts above the limit go to a referral queue.
Every change to a amer project depot is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| project ref | str | 10 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| effective date | date | 8 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| country code | code | 2 |
| container count | int | 5 |

Owner: Underwriting team.
