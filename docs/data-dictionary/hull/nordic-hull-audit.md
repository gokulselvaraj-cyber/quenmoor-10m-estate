# Nordic Hull Audit

Underwriting authority limits apply to the nordic hull audit; amounts above the limit go to a referral queue.
Every change to a nordic hull audit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| hull ref | str | 10 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| settlement date | date | 8 |
| contact email | str | 80 |
| insured name | str | 60 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| line count | int | 5 |
| broker ref | str | 14 |

Owner: Underwriting team.
