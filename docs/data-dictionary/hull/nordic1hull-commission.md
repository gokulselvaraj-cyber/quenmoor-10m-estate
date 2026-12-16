# Nordic1Hull Commission

Finance reconciles the nordic1hull commission totals against the ledger at the end of each period.
Every change to a nordic1hull commission is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| hull ref | str | 10 |
| contact email | str | 80 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| created by | str | 12 |

Owner: Operations team.
