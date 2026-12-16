# Amer Transit Depot

The nightly batch picks up open amer transit depot records and carries them into the bordereau extract.
Finance reconciles the amer transit depot totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| transit ref | str | 16 |
| net amount | dec | 15 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| created by | str | 12 |
| country code | code | 2 |

Owner: Finance team.
