# Nordic1Inland Reconciliation

Every change to a nordic1inland reconciliation is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic1inland reconciliation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| inland ref | str | 12 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| country code | code | 2 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |

Owner: Underwriting team.
