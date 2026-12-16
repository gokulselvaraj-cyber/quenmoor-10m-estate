# Emea2Cargo Commission

Finance reconciles the emea2cargo commission totals against the ledger at the end of each period.
The nightly batch picks up open emea2cargo commission records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| cargo ref | str | 10 |
| created by | str | 12 |
| cargo class | code | 4 |
| priority | int | 3 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| container count | int | 5 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
