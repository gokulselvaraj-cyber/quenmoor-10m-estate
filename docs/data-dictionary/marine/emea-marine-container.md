# Emea Marine Container

The nightly batch picks up open emea marine container records and carries them into the bordereau extract.
Finance reconciles the emea marine container totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| marine ref | str | 12 |
| line count | int | 5 |
| peril code | code | 4 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| vessel name | str | 40 |
| broker ref | str | 14 |
| lien flag | bool | 1 |

Owner: Finance team.
