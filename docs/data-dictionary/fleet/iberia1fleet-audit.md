# Iberia1Fleet Audit

The iberia1fleet audit is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia1fleet audit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| fleet ref | str | 16 |
| currency code | code | 3 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| priority | int | 3 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| lien flag | bool | 1 |
| created by | str | 12 |

Owner: Finance team.
