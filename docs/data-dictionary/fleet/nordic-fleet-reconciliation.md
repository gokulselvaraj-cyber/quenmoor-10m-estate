# Nordic Fleet Reconciliation

Underwriting authority limits apply to the nordic fleet reconciliation; amounts above the limit go to a referral queue.
Every change to a nordic fleet reconciliation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| fleet ref | str | 12 |
| approved flag | bool | 1 |
| country code | code | 2 |
| tax amount | dec | 13 |
| insured name | str | 60 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |

Owner: Reinsurance team.
