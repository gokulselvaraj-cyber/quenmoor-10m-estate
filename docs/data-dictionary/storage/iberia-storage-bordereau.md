# Iberia Storage Bordereau

Underwriting authority limits apply to the iberia storage bordereau; amounts above the limit go to a referral queue.
The nightly batch picks up open iberia storage bordereau records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| storage ref | str | 10 |
| updated ts | ts | 26 |
| priority | int | 3 |
| line count | int | 5 |
| contact email | str | 80 |
| insured name | str | 60 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |

Owner: Finance team.
