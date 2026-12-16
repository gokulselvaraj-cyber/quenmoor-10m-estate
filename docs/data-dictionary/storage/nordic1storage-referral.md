# Nordic1Storage Referral

The nightly batch picks up open nordic1storage referral records and carries them into the bordereau extract.
Finance reconciles the nordic1storage referral totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| storage ref | str | 12 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |

Owner: Finance team.
