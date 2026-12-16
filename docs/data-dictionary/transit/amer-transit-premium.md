# Amer Transit Premium

Underwriting authority limits apply to the amer transit premium; amounts above the limit go to a referral queue.
Every change to a amer transit premium is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| transit ref | str | 12 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| container count | int | 5 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| quantity | int | 9 |

Owner: Reinsurance team.
