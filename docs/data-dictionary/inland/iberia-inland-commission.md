# Iberia Inland Commission

The nightly batch picks up open iberia inland commission records and carries them into the bordereau extract.
Underwriting authority limits apply to the iberia inland commission; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| inland ref | str | 16 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| created by | str | 12 |
| cargo class | code | 4 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
