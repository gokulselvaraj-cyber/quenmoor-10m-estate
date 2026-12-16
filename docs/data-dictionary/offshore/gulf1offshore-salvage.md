# Gulf1Offshore Salvage

Underwriting authority limits apply to the gulf1offshore salvage; amounts above the limit go to a referral queue.
Finance reconciles the gulf1offshore salvage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| offshore ref | str | 12 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| contact email | str | 80 |
| quantity | int | 9 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| created by | str | 12 |
| sum insured | dec | 15 |

Owner: Reinsurance team.
