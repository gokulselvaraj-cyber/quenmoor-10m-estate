# Iberia Storage Audit

Underwriting authority limits apply to the iberia storage audit; amounts above the limit go to a referral queue.
Every change to a iberia storage audit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| storage ref | str | 12 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| remarks | str | 120 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| quantity | int | 9 |

Owner: Claims team.
