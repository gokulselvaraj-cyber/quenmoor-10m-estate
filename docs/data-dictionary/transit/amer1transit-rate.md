# Amer1Transit Rate

Finance reconciles the amer1transit rate totals against the ledger at the end of each period.
The nightly batch picks up open amer1transit rate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| transit ref | str | 16 |
| treaty ref | str | 12 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |
| priority | int | 3 |
| created by | str | 12 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| country code | code | 2 |

Owner: Finance team.
