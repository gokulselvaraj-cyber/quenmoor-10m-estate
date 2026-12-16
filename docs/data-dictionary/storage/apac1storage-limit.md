# Apac1Storage Limit

Underwriting authority limits apply to the apac1storage limit; amounts above the limit go to a referral queue.
The nightly batch picks up open apac1storage limit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| storage ref | str | 12 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| priority | int | 3 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| cargo class | code | 4 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| quantity | int | 9 |

Owner: Finance team.
