# Baltic Cargo Referral

The nightly batch picks up open baltic cargo referral records and carries them into the bordereau extract.
Finance reconciles the baltic cargo referral totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| cargo ref | str | 10 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| priority | int | 3 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| status code | code | 3 |
| approved flag | bool | 1 |

Owner: Underwriting team.
