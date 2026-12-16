# Baltic Marine Reconciliation

Underwriting authority limits apply to the baltic marine reconciliation; amounts above the limit go to a referral queue.
Every change to a baltic marine reconciliation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| marine ref | str | 12 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |

Owner: Underwriting team.
