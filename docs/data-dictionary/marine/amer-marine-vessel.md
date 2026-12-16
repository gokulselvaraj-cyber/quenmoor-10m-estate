# Amer Marine Vessel

The nightly batch picks up open amer marine vessel records and carries them into the bordereau extract.
Finance reconciles the amer marine vessel totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| marine ref | str | 10 |
| broker ref | str | 14 |
| created by | str | 12 |
| quantity | int | 9 |
| container count | int | 5 |
| expiry date | date | 8 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.
