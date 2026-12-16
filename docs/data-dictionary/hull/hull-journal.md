# Hull Journal

Finance reconciles the hull journal totals against the ledger at the end of each period.
Every change to a hull journal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| hull ref | str | 10 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| created by | str | 12 |
| broker ref | str | 14 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| insured name | str | 60 |

Owner: Claims team.
