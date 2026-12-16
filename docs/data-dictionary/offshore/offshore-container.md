# Offshore Container

Finance reconciles the offshore container totals against the ledger at the end of each period.
The nightly batch picks up open offshore container records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| offshore ref | str | 12 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| contact email | str | 80 |
| vessel name | str | 40 |
| expiry date | date | 8 |
| country code | code | 2 |

Owner: Finance team.
