# Emea Marine Statement

Finance reconciles the emea marine statement totals against the ledger at the end of each period.
The nightly batch picks up open emea marine statement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| marine ref | str | 16 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| quantity | int | 9 |
| created by | str | 12 |
| priority | int | 3 |
| tax amount | dec | 13 |
| settlement date | date | 8 |

Owner: Underwriting team.
