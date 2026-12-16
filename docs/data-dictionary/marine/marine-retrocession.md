# Marine Retrocession

Finance reconciles the marine retrocession totals against the ledger at the end of each period.
Underwriting authority limits apply to the marine retrocession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| marine ref | str | 12 |
| treaty ref | str | 12 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| country code | code | 2 |
| broker ref | str | 14 |
| net amount | dec | 15 |
| remarks | str | 120 |
| created by | str | 12 |

Owner: Operations team.
