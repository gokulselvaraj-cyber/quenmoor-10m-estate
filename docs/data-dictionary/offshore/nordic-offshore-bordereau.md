# Nordic Offshore Bordereau

Finance reconciles the nordic offshore bordereau totals against the ledger at the end of each period.
The nightly batch picks up open nordic offshore bordereau records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| offshore ref | str | 10 |
| country code | code | 2 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| priority | int | 3 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| line count | int | 5 |

Owner: Operations team.
