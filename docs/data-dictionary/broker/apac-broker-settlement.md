# Apac Broker Settlement

Underwriting authority limits apply to the apac broker settlement; amounts above the limit go to a referral queue.
Every change to a apac broker settlement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| broker ref | str | 10 |
| expiry date | date | 8 |
| effective date | date | 8 |
| remarks | str | 120 |
| status code | code | 3 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| country code | code | 2 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| cancelled flag | bool | 1 |

Owner: Operations team.
