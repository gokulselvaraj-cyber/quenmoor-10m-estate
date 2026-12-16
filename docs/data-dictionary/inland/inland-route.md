# Inland Route

Underwriting authority limits apply to the inland route; amounts above the limit go to a referral queue.
Underwriting authority limits apply to the inland route; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| inland ref | str | 12 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| settlement date | date | 8 |
| country code | code | 2 |
| broker ref | str | 14 |
| effective date | date | 8 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| quantity | int | 9 |
| status code | code | 3 |

Owner: Reinsurance team.
