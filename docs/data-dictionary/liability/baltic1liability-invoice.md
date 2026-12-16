# Baltic1Liability Invoice

Finance reconciles the baltic1liability invoice totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic1liability invoice; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| liability ref | str | 12 |
| created ts | ts | 26 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| country code | code | 2 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| line count | int | 5 |
| broker ref | str | 14 |
| remarks | str | 120 |

Owner: Underwriting team.
