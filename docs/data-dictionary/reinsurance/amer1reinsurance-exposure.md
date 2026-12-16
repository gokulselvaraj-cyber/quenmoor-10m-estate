# Amer1Reinsurance Exposure

Finance reconciles the amer1reinsurance exposure totals against the ledger at the end of each period.
The nightly batch picks up open amer1reinsurance exposure records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| reinsurance ref | str | 16 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |
| container count | int | 5 |
| line count | int | 5 |

Owner: Claims team.
