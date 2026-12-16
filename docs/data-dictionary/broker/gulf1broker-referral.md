# Gulf1Broker Referral

The nightly batch picks up open gulf1broker referral records and carries them into the bordereau extract.
Finance reconciles the gulf1broker referral totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| broker ref | str | 12 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| line count | int | 5 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| priority | int | 3 |
| remarks | str | 120 |

Owner: Finance team.
