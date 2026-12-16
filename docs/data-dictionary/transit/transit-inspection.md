# Transit Inspection

Finance reconciles the transit inspection totals against the ledger at the end of each period.
Underwriting authority limits apply to the transit inspection; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| transit ref | str | 16 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| line count | int | 5 |
| contact email | str | 80 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |

Owner: Finance team.
