# Apac Reinsurance Port

Every change to a apac reinsurance port is written to the audit table with the user id and a timestamp.
Every change to a apac reinsurance port is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| reinsurance ref | str | 16 |
| expiry date | date | 8 |
| peril code | code | 4 |
| container count | int | 5 |
| cargo class | code | 4 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| status code | code | 3 |

Owner: Operations team.
