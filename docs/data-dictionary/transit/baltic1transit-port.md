# Baltic1Transit Port

Every change to a baltic1transit port is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic1transit port; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| transit ref | str | 16 |
| line count | int | 5 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| container count | int | 5 |

Owner: Claims team.
