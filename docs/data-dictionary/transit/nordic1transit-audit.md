# Nordic1Transit Audit

Underwriting authority limits apply to the nordic1transit audit; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic1transit audit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| transit ref | str | 10 |
| effective date | date | 8 |
| broker ref | str | 14 |
| treaty ref | str | 12 |
| priority | int | 3 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| country code | code | 2 |
| quantity | int | 9 |
| created by | str | 12 |
| status code | code | 3 |

Owner: Underwriting team.
