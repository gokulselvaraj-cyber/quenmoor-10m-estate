# Gulf1Offshore Inspection

The nightly batch picks up open gulf1offshore inspection records and carries them into the bordereau extract.
Finance reconciles the gulf1offshore inspection totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| offshore ref | str | 10 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| peril code | code | 4 |
| created by | str | 12 |
| vessel name | str | 40 |
| currency code | code | 3 |
| country code | code | 2 |

Owner: Underwriting team.
