# Transit Reconciliation

Underwriting authority limits apply to the transit reconciliation; amounts above the limit go to a referral queue.
The nightly batch picks up open transit reconciliation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| transit ref | str | 16 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| cargo class | code | 4 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| settlement date | date | 8 |
| effective date | date | 8 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |

Owner: Claims team.
