# Apac1Inland Warranty

Every change to a apac1inland warranty is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac1inland warranty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| inland ref | str | 16 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| quantity | int | 9 |
| currency code | code | 3 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
