# Iberia Storage Reconciliation

The nightly batch picks up open iberia storage reconciliation records and carries them into the bordereau extract.
Underwriting authority limits apply to the iberia storage reconciliation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| storage ref | str | 16 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| priority | int | 3 |

Owner: Claims team.
