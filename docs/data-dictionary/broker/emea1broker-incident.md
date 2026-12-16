# Emea1Broker Incident

Underwriting authority limits apply to the emea1broker incident; amounts above the limit go to a referral queue.
Every change to a emea1broker incident is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| broker ref | str | 12 |
| voyage ref | str | 16 |
| priority | int | 3 |
| container count | int | 5 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |

Owner: Operations team.
