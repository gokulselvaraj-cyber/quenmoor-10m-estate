# Nordic1Storage Currency

The nightly batch picks up open nordic1storage currency records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic1storage currency; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| storage ref | str | 10 |
| created by | str | 12 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| vessel name | str | 40 |
| container count | int | 5 |
| treaty ref | str | 12 |
| broker ref | str | 14 |
| port of discharge | str | 5 |
| expiry date | date | 8 |

Owner: Underwriting team.
