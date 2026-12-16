# Nordic Inland Reconciliation

Underwriting authority limits apply to the nordic inland reconciliation; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic inland reconciliation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| inland ref | str | 16 |
| created by | str | 12 |
| status code | code | 3 |
| country code | code | 2 |
| insured name | str | 60 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| surveyor ref | str | 12 |

Owner: Operations team.
