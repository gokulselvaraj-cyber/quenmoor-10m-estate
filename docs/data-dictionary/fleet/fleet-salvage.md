# Fleet Salvage

Underwriting authority limits apply to the fleet salvage; amounts above the limit go to a referral queue.
Finance reconciles the fleet salvage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| fleet ref | str | 12 |
| status code | code | 3 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |

Owner: Reinsurance team.
