# Baltic1Transit Container

Finance reconciles the baltic1transit container totals against the ledger at the end of each period.
Every change to a baltic1transit container is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| transit ref | str | 10 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| created by | str | 12 |
| treaty ref | str | 12 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| country code | code | 2 |
| peril code | code | 4 |

Owner: Claims team.
