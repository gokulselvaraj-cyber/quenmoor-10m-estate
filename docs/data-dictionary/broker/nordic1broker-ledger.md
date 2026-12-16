# Nordic1Broker Ledger

Every change to a nordic1broker ledger is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic1broker ledger; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| broker ref | str | 10 |
| voyage ref | str | 16 |
| priority | int | 3 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| created by | str | 12 |
| insured name | str | 60 |
| expiry date | date | 8 |

Owner: Finance team.
