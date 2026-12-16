# Nordic1Storage Slip

Underwriting authority limits apply to the nordic1storage slip; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic1storage slip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| storage ref | str | 12 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| priority | int | 3 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| status code | code | 3 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| expiry date | date | 8 |

Owner: Reinsurance team.
