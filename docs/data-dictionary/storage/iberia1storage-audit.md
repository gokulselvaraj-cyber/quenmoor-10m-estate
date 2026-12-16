# Iberia1Storage Audit

The iberia1storage audit is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia1storage audit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| storage ref | str | 12 |
| priority | int | 3 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| status code | code | 3 |
| quantity | int | 9 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| currency code | code | 3 |
| lien flag | bool | 1 |

Owner: Underwriting team.
