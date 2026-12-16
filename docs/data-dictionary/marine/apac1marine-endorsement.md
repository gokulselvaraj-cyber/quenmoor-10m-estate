# Apac1Marine Endorsement

The nightly batch picks up open apac1marine endorsement records and carries them into the bordereau extract.
Finance reconciles the apac1marine endorsement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| marine ref | str | 10 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| effective date | date | 8 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
