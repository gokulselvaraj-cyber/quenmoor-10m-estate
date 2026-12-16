# Nordic Transit Reconciliation

The nordic transit reconciliation is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic transit reconciliation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| transit ref | str | 16 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| tax amount | dec | 13 |
| priority | int | 3 |
| gross amount | dec | 15 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| container count | int | 5 |

Owner: Finance team.
