# Iberia1Storage Payment

Underwriting authority limits apply to the iberia1storage payment; amounts above the limit go to a referral queue.
Finance reconciles the iberia1storage payment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| storage ref | str | 12 |
| lien flag | bool | 1 |
| country code | code | 2 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| status code | code | 3 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
