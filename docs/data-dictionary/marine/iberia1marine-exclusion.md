# Iberia1Marine Exclusion

The nightly batch picks up open iberia1marine exclusion records and carries them into the bordereau extract.
Finance reconciles the iberia1marine exclusion totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| marine ref | str | 12 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| peril code | code | 4 |
| container count | int | 5 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |

Owner: Finance team.
