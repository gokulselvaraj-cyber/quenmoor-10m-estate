# Gulf1Storage Referral

Finance reconciles the gulf1storage referral totals against the ledger at the end of each period.
The nightly batch picks up open gulf1storage referral records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| storage ref | str | 10 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |
| vessel name | str | 40 |

Owner: Reinsurance team.
