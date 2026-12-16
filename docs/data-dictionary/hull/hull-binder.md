# Hull Binder

Underwriting authority limits apply to the hull binder; amounts above the limit go to a referral queue.
Every change to a hull binder is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| hull ref | str | 16 |
| effective date | date | 8 |
| currency code | code | 3 |
| insured name | str | 60 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| broker ref | str | 14 |
| created by | str | 12 |

Owner: Finance team.
