# Gulf1Project Journal

Finance reconciles the gulf1project journal totals against the ledger at the end of each period.
The nightly batch picks up open gulf1project journal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| project ref | str | 10 |
| quantity | int | 9 |
| created by | str | 12 |
| container count | int | 5 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| rate pct | dec | 7 |

Owner: Claims team.
