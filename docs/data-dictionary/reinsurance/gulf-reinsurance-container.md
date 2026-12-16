# Gulf Reinsurance Container

Underwriting authority limits apply to the gulf reinsurance container; amounts above the limit go to a referral queue.
Finance reconciles the gulf reinsurance container totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| reinsurance ref | str | 12 |
| settlement date | date | 8 |
| priority | int | 3 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| container count | int | 5 |

Owner: Underwriting team.
