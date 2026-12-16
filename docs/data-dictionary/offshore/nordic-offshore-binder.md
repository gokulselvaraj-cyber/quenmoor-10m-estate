# Nordic Offshore Binder

Finance reconciles the nordic offshore binder totals against the ledger at the end of each period.
The nightly batch picks up open nordic offshore binder records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| offshore ref | str | 10 |
| expiry date | date | 8 |
| container count | int | 5 |
| priority | int | 3 |
| status code | code | 3 |
| created ts | ts | 26 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| country code | code | 2 |

Owner: Reinsurance team.
