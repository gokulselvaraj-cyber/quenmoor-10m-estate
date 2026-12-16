# Apac Broker Adjuster

Underwriting authority limits apply to the apac broker adjuster; amounts above the limit go to a referral queue.
Finance reconciles the apac broker adjuster totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| broker ref | str | 10 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| country code | code | 2 |
| created by | str | 12 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| status code | code | 3 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
