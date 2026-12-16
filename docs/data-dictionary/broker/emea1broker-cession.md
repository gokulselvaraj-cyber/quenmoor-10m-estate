# Emea1Broker Cession

Every change to a emea1broker cession is written to the audit table with the user id and a timestamp.
Every change to a emea1broker cession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| broker ref | str | 16 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| country code | code | 2 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| status code | code | 3 |
| gross amount | dec | 15 |

Owner: Operations team.
