# Amer Offshore Adjuster

Finance reconciles the amer offshore adjuster totals against the ledger at the end of each period.
The nightly batch picks up open amer offshore adjuster records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| offshore ref | str | 12 |
| net amount | dec | 15 |
| country code | code | 2 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
