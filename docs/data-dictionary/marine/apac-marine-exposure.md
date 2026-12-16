# Apac Marine Exposure

Finance reconciles the apac marine exposure totals against the ledger at the end of each period.
The nightly batch picks up open apac marine exposure records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| marine ref | str | 16 |
| currency code | code | 3 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |
| country code | code | 2 |

Owner: Reinsurance team.
