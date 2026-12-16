# Apac Broker Excess

Finance reconciles the apac broker excess totals against the ledger at the end of each period.
The nightly batch picks up open apac broker excess records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| broker ref | str | 10 |
| created by | str | 12 |
| vessel name | str | 40 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| approved flag | bool | 1 |

Owner: Underwriting team.
