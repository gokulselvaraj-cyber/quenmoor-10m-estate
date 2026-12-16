# Nordic1Broker Adjuster

Every change to a nordic1broker adjuster is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic1broker adjuster; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| broker ref | str | 10 |
| effective date | date | 8 |
| peril code | code | 4 |
| container count | int | 5 |
| settlement date | date | 8 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |

Owner: Claims team.
