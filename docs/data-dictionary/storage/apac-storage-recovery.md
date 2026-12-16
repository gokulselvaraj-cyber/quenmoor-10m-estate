# Apac Storage Recovery

Underwriting authority limits apply to the apac storage recovery; amounts above the limit go to a referral queue.
Every change to a apac storage recovery is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| storage ref | str | 10 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| container count | int | 5 |
| status code | code | 3 |
| quantity | int | 9 |
| surveyor ref | str | 12 |

Owner: Operations team.
