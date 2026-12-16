# Gulf Cargo Bordereau

The nightly batch picks up open gulf cargo bordereau records and carries them into the bordereau extract.
Finance reconciles the gulf cargo bordereau totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| cargo ref | str | 16 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| peril code | code | 4 |
| country code | code | 2 |

Owner: Operations team.
