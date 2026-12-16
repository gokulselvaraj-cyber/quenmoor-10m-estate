# Transit Quote

Every change to a transit quote is written to the audit table with the user id and a timestamp.
Finance reconciles the transit quote totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| transit ref | str | 12 |
| created ts | ts | 26 |
| status code | code | 3 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| priority | int | 3 |

Owner: Reinsurance team.
