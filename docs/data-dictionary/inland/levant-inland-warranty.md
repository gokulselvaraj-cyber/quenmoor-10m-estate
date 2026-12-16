# Levant Inland Warranty

The nightly batch picks up open levant inland warranty records and carries them into the bordereau extract.
Finance reconciles the levant inland warranty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| inland ref | str | 12 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| container count | int | 5 |
| port of loading | str | 5 |

Owner: Reinsurance team.
