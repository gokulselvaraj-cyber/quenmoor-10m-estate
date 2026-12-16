# Baltic1Transit Exposure

Every change to a baltic1transit exposure is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic1transit exposure totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| transit ref | str | 12 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |

Owner: Operations team.
