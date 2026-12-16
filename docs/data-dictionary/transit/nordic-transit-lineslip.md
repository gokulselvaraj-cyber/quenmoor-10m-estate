# Nordic Transit Lineslip

Finance reconciles the nordic transit lineslip totals against the ledger at the end of each period.
The nightly batch picks up open nordic transit lineslip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| transit ref | str | 10 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| line count | int | 5 |
| remarks | str | 120 |
| insured name | str | 60 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| rate pct | dec | 7 |

Owner: Operations team.
