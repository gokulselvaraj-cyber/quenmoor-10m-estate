# Levant Inland Commission

Finance reconciles the levant inland commission totals against the ledger at the end of each period.
The nightly batch picks up open levant inland commission records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| inland ref | str | 12 |
| priority | int | 3 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| insured name | str | 60 |

Owner: Operations team.
