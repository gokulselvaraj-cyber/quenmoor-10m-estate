# Baltic1Hull Tariff

Finance reconciles the baltic1hull tariff totals against the ledger at the end of each period.
The nightly batch picks up open baltic1hull tariff records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| hull ref | str | 12 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| priority | int | 3 |
| peril code | code | 4 |
| created ts | ts | 26 |
| expiry date | date | 8 |

Owner: Claims team.
