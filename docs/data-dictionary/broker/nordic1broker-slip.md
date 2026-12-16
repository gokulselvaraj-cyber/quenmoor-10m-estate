# Nordic1Broker Slip

Finance reconciles the nordic1broker slip totals against the ledger at the end of each period.
The nightly batch picks up open nordic1broker slip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| broker ref | str | 12 |
| vessel name | str | 40 |
| insured name | str | 60 |
| treaty ref | str | 12 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
