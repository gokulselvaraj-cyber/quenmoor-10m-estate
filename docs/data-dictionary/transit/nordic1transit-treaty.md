# Nordic1Transit Treaty

The nightly batch picks up open nordic1transit treaty records and carries them into the bordereau extract.
Finance reconciles the nordic1transit treaty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| transit ref | str | 12 |
| contact email | str | 80 |
| country code | code | 2 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| effective date | date | 8 |
| peril code | code | 4 |
| broker ref | str | 14 |
| voyage ref | str | 16 |

Owner: Underwriting team.
