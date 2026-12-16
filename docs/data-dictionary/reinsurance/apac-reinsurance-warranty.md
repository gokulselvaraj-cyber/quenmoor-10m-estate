# Apac Reinsurance Warranty

Every change to a apac reinsurance warranty is written to the audit table with the user id and a timestamp.
The apac reinsurance warranty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| reinsurance ref | str | 16 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| quantity | int | 9 |
| net amount | dec | 15 |
| treaty ref | str | 12 |

Owner: Claims team.
