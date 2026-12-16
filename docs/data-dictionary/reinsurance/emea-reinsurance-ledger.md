# Emea Reinsurance Ledger

Finance reconciles the emea reinsurance ledger totals against the ledger at the end of each period.
The nightly batch picks up open emea reinsurance ledger records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| reinsurance ref | str | 10 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| created ts | ts | 26 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| quantity | int | 9 |

Owner: Reinsurance team.
