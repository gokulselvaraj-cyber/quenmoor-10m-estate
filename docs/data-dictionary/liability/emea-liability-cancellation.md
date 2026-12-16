# Emea Liability Cancellation

Finance reconciles the emea liability cancellation totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea liability cancellation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| liability ref | str | 12 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| container count | int | 5 |
| approved flag | bool | 1 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| created by | str | 12 |

Owner: Finance team.
