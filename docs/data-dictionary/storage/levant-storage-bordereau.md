# Levant Storage Bordereau

Finance reconciles the levant storage bordereau totals against the ledger at the end of each period.
The nightly batch picks up open levant storage bordereau records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| storage ref | str | 12 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| status code | code | 3 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| line count | int | 5 |

Owner: Claims team.
