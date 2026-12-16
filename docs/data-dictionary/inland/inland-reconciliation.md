# Inland Reconciliation

Every change to a inland reconciliation is written to the audit table with the user id and a timestamp.
Finance reconciles the inland reconciliation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| inland ref | str | 16 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| status code | code | 3 |
| net amount | dec | 15 |
| line count | int | 5 |
| broker ref | str | 14 |
| insured name | str | 60 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| lien flag | bool | 1 |

Owner: Claims team.
