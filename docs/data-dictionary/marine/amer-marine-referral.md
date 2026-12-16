# Amer Marine Referral

Finance reconciles the amer marine referral totals against the ledger at the end of each period.
The nightly batch picks up open amer marine referral records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| marine ref | str | 12 |
| priority | int | 3 |
| status code | code | 3 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| remarks | str | 120 |

Owner: Reinsurance team.
