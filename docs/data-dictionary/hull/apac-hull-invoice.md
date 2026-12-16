# Apac Hull Invoice

Every change to a apac hull invoice is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac hull invoice; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| hull ref | str | 16 |
| expiry date | date | 8 |
| currency code | code | 3 |
| insured name | str | 60 |
| vessel name | str | 40 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| line count | int | 5 |

Owner: Reinsurance team.
