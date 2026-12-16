# Gulf1Cargo Instalment

Finance reconciles the gulf1cargo instalment totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf1cargo instalment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| cargo ref | str | 10 |
| settlement date | date | 8 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| line count | int | 5 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
