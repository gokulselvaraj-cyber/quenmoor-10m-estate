# Nordic Hull Insured

Underwriting authority limits apply to the nordic hull insured; amounts above the limit go to a referral queue.
Every change to a nordic hull insured is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| hull ref | str | 10 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.
