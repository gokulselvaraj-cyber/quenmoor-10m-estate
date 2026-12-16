# Emea2Marine Policy

Every change to a emea2marine policy is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea2marine policy; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| marine ref | str | 16 |
| container count | int | 5 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| peril code | code | 4 |
| cargo class | code | 4 |
| line count | int | 5 |
| contact email | str | 80 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| quantity | int | 9 |

Owner: Operations team.
