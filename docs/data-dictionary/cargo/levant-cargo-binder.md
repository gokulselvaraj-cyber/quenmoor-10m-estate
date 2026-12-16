# Levant Cargo Binder

Underwriting authority limits apply to the levant cargo binder; amounts above the limit go to a referral queue.
Every change to a levant cargo binder is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| cargo ref | str | 16 |
| country code | code | 2 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |

Owner: Finance team.
