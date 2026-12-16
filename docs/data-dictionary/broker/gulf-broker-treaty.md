# Gulf Broker Treaty

Underwriting authority limits apply to the gulf broker treaty; amounts above the limit go to a referral queue.
Every change to a gulf broker treaty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| broker ref | str | 16 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| currency code | code | 3 |
| line count | int | 5 |

Owner: Reinsurance team.
