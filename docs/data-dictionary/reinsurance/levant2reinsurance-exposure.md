# Levant2Reinsurance Exposure

The nightly batch picks up open levant2reinsurance exposure records and carries them into the bordereau extract.
Finance reconciles the levant2reinsurance exposure totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| reinsurance ref | str | 10 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| remarks | str | 120 |
| country code | code | 2 |
| status code | code | 3 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| priority | int | 3 |
| line count | int | 5 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| rate pct | dec | 7 |

Owner: Claims team.
