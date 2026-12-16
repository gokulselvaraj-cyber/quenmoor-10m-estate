# Nordic1Liability Audit

Finance reconciles the nordic1liability audit totals against the ledger at the end of each period.
The nightly batch picks up open nordic1liability audit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| liability ref | str | 12 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |
| expiry date | date | 8 |
| status code | code | 3 |
| updated ts | ts | 26 |
| insured name | str | 60 |

Owner: Claims team.
