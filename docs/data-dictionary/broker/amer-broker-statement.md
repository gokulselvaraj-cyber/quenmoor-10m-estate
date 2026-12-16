# Amer Broker Statement

The nightly batch picks up open amer broker statement records and carries them into the bordereau extract.
Finance reconciles the amer broker statement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| broker ref | str | 10 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| line count | int | 5 |
| effective date | date | 8 |
| lien flag | bool | 1 |

Owner: Reinsurance team.
