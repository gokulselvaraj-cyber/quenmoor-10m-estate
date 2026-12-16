# Apac Reinsurance Reconciliation

The nightly batch picks up open apac reinsurance reconciliation records and carries them into the bordereau extract.
Underwriting authority limits apply to the apac reinsurance reconciliation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| reinsurance ref | str | 16 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| line count | int | 5 |
| cargo class | code | 4 |
| priority | int | 3 |
| vessel name | str | 40 |
| status code | code | 3 |
| settlement date | date | 8 |
| broker ref | str | 14 |

Owner: Finance team.
