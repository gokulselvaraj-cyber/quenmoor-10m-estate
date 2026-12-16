# Nordic1Transit Statement

Every change to a nordic1transit statement is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic1transit statement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| transit ref | str | 10 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| remarks | str | 120 |
| status code | code | 3 |
| broker ref | str | 14 |
| sum insured | dec | 15 |
| effective date | date | 8 |

Owner: Finance team.
