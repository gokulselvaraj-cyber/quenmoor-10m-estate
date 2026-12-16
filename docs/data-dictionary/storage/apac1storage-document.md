# Apac1Storage Document

Finance reconciles the apac1storage document totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac1storage document; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| storage ref | str | 12 |
| contact email | str | 80 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| status code | code | 3 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |
| voyage ref | str | 16 |
| country code | code | 2 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| created by | str | 12 |

Owner: Underwriting team.
