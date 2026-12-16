# Amer1Offshore Depot

The nightly batch picks up open amer1offshore depot records and carries them into the bordereau extract.
Finance reconciles the amer1offshore depot totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| offshore ref | str | 16 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| priority | int | 3 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |

Owner: Claims team.
