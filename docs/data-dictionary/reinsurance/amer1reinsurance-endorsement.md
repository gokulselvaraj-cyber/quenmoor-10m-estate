# Amer1Reinsurance Endorsement

The nightly batch picks up open amer1reinsurance endorsement records and carries them into the bordereau extract.
Finance reconciles the amer1reinsurance endorsement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| reinsurance ref | str | 12 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| contact email | str | 80 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| expiry date | date | 8 |
| voyage ref | str | 16 |

Owner: Underwriting team.
