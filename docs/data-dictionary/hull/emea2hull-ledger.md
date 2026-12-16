# Emea2Hull Ledger

The nightly batch picks up open emea2hull ledger records and carries them into the bordereau extract.
Finance reconciles the emea2hull ledger totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| hull ref | str | 16 |
| vessel name | str | 40 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| priority | int | 3 |
| settlement date | date | 8 |
| created by | str | 12 |
| expiry date | date | 8 |

Owner: Finance team.
