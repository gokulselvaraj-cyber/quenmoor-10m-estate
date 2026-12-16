# Baltic Marine Bordereau

The nightly batch picks up open baltic marine bordereau records and carries them into the bordereau extract.
Finance reconciles the baltic marine bordereau totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| marine ref | str | 10 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| priority | int | 3 |
| created by | str | 12 |
| cargo class | code | 4 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |

Owner: Finance team.
