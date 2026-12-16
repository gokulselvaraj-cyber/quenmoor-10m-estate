# Gulf Offshore Referral

Finance reconciles the gulf offshore referral totals against the ledger at the end of each period.
The nightly batch picks up open gulf offshore referral records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| offshore ref | str | 10 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| remarks | str | 120 |
| country code | code | 2 |
| treaty ref | str | 12 |
| effective date | date | 8 |
| insured name | str | 60 |
| net amount | dec | 15 |
| status code | code | 3 |

Owner: Reinsurance team.
