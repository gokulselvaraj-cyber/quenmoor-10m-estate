# Apac1Fleet Audit

The nightly batch picks up open apac1fleet audit records and carries them into the bordereau extract.
The nightly batch picks up open apac1fleet audit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| fleet ref | str | 16 |
| country code | code | 2 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| created by | str | 12 |
| peril code | code | 4 |
| status code | code | 3 |
| priority | int | 3 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
