# Iberia1Liability Referral

Finance reconciles the iberia1liability referral totals against the ledger at the end of each period.
The nightly batch picks up open iberia1liability referral records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| liability ref | str | 16 |
| remarks | str | 120 |
| broker ref | str | 14 |
| updated ts | ts | 26 |
| status code | code | 3 |
| created ts | ts | 26 |
| currency code | code | 3 |
| created by | str | 12 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| insured name | str | 60 |

Owner: Underwriting team.
