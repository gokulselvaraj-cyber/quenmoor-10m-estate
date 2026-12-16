# Levant2Reinsurance Port

Every change to a levant2reinsurance port is written to the audit table with the user id and a timestamp.
Every change to a levant2reinsurance port is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| reinsurance ref | str | 10 |
| expiry date | date | 8 |
| country code | code | 2 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| priority | int | 3 |
| effective date | date | 8 |
| approved flag | bool | 1 |

Owner: Claims team.
