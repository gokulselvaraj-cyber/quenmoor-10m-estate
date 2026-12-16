# Emea2Broker Policy

The emea2broker policy is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea2broker policy is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| broker ref | str | 10 |
| created by | str | 12 |
| priority | int | 3 |
| quantity | int | 9 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |

Owner: Operations team.
