# Apac Inland Audit

Underwriting authority limits apply to the apac inland audit; amounts above the limit go to a referral queue.
Every change to a apac inland audit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| inland ref | str | 16 |
| quantity | int | 9 |
| peril code | code | 4 |
| vessel name | str | 40 |
| country code | code | 2 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| expiry date | date | 8 |
| net amount | dec | 15 |

Owner: Finance team.
