# Amer1Liability Depot

The nightly batch picks up open amer1liability depot records and carries them into the bordereau extract.
Finance reconciles the amer1liability depot totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| liability ref | str | 16 |
| insured name | str | 60 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |

Owner: Claims team.
