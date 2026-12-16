# Emea Marine Cession

Finance reconciles the emea marine cession totals against the ledger at the end of each period.
The nightly batch picks up open emea marine cession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| marine ref | str | 16 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| created by | str | 12 |
| remarks | str | 120 |
| line count | int | 5 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |

Owner: Finance team.
