# Iberia Inland Condition

Every change to a iberia inland condition is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia inland condition; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| inland ref | str | 10 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| cargo class | code | 4 |
| effective date | date | 8 |
| country code | code | 2 |

Owner: Underwriting team.
