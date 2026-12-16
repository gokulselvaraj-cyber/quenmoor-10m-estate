# Emea1Broker Currency

Underwriting authority limits apply to the emea1broker currency; amounts above the limit go to a referral queue.
Every change to a emea1broker currency is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| broker ref | str | 16 |
| priority | int | 3 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| status code | code | 3 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
