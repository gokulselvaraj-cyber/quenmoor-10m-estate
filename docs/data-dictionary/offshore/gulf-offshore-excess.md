# Gulf Offshore Excess

The nightly batch picks up open gulf offshore excess records and carries them into the bordereau extract.
Finance reconciles the gulf offshore excess totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| offshore ref | str | 16 |
| priority | int | 3 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| updated ts | ts | 26 |

Owner: Underwriting team.
