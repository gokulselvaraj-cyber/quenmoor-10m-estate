# Iberia Project Reconciliation

Underwriting authority limits apply to the iberia project reconciliation; amounts above the limit go to a referral queue.
The nightly batch picks up open iberia project reconciliation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| project ref | str | 10 |
| line count | int | 5 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| contact email | str | 80 |
| created ts | ts | 26 |

Owner: Finance team.
