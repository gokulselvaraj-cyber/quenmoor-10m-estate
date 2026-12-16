# Baltic Broker Port

Every change to a baltic broker port is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic broker port; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| broker ref | str | 16 |
| port of loading | str | 5 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| status code | code | 3 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |
| container count | int | 5 |

Owner: Claims team.
