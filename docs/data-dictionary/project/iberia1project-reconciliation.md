# Iberia1Project Reconciliation

Underwriting authority limits apply to the iberia1project reconciliation; amounts above the limit go to a referral queue.
Every change to a iberia1project reconciliation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| project ref | str | 16 |
| contact email | str | 80 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| sum insured | dec | 15 |
| country code | code | 2 |
| priority | int | 3 |

Owner: Underwriting team.
