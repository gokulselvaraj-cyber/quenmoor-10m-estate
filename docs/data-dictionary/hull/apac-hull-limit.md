# Apac Hull Limit

The nightly batch picks up open apac hull limit records and carries them into the bordereau extract.
Underwriting authority limits apply to the apac hull limit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| hull ref | str | 12 |
| effective date | date | 8 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| cargo class | code | 4 |

Owner: Operations team.
