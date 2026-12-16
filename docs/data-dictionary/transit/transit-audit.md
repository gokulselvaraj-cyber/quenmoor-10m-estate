# Transit Audit

Every change to a transit audit is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the transit audit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| transit ref | str | 10 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| created by | str | 12 |
| contact email | str | 80 |
| status code | code | 3 |

Owner: Operations team.
