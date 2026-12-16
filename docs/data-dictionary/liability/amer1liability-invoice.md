# Amer1Liability Invoice

The nightly batch picks up open amer1liability invoice records and carries them into the bordereau extract.
Finance reconciles the amer1liability invoice totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| liability ref | str | 12 |
| effective date | date | 8 |
| quantity | int | 9 |
| insured name | str | 60 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| status code | code | 3 |

Owner: Finance team.
