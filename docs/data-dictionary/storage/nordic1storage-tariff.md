# Nordic1Storage Tariff

The nightly batch picks up open nordic1storage tariff records and carries them into the bordereau extract.
Finance reconciles the nordic1storage tariff totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| storage ref | str | 16 |
| priority | int | 3 |
| vessel name | str | 40 |
| quantity | int | 9 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| country code | code | 2 |

Owner: Claims team.
