# Amer Offshore Incident

Finance reconciles the amer offshore incident totals against the ledger at the end of each period.
The nightly batch picks up open amer offshore incident records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| offshore ref | str | 12 |
| approved flag | bool | 1 |
| priority | int | 3 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| treaty ref | str | 12 |
| effective date | date | 8 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| cargo class | code | 4 |

Owner: Finance team.
