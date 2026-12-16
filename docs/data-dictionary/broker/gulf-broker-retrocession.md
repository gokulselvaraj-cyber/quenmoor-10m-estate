# Gulf Broker Retrocession

Underwriting authority limits apply to the gulf broker retrocession; amounts above the limit go to a referral queue.
Finance reconciles the gulf broker retrocession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| broker ref | str | 16 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| priority | int | 3 |
| tax amount | dec | 13 |
| created by | str | 12 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
