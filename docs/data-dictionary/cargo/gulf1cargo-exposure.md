# Gulf1Cargo Exposure

The nightly batch picks up open gulf1cargo exposure records and carries them into the bordereau extract.
Finance reconciles the gulf1cargo exposure totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| cargo ref | str | 12 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| contact email | str | 80 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| status code | code | 3 |
| broker ref | str | 14 |
| lien flag | bool | 1 |

Owner: Operations team.
