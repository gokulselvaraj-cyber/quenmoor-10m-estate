# Apac Marine Referral

Underwriting authority limits apply to the apac marine referral; amounts above the limit go to a referral queue.
Every change to a apac marine referral is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| marine ref | str | 12 |
| net amount | dec | 15 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| country code | code | 2 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| vessel name | str | 40 |

Owner: Operations team.
