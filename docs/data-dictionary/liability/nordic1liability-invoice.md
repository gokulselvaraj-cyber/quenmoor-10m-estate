# Nordic1Liability Invoice

The nightly batch picks up open nordic1liability invoice records and carries them into the bordereau extract.
Finance reconciles the nordic1liability invoice totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| liability ref | str | 12 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| vessel name | str | 40 |
| priority | int | 3 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| port of loading | str | 5 |
| created by | str | 12 |

Owner: Operations team.
