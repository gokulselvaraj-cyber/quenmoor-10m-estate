# Nordic1Transit Reconciliation

Underwriting authority limits apply to the nordic1transit reconciliation; amounts above the limit go to a referral queue.
Every change to a nordic1transit reconciliation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| transit ref | str | 16 |
| expiry date | date | 8 |
| quantity | int | 9 |
| line count | int | 5 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
