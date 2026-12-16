# Nordic1Hull Premium

The nightly batch picks up open nordic1hull premium records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic1hull premium; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| hull ref | str | 16 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| line count | int | 5 |
| container count | int | 5 |
| insured name | str | 60 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| tax amount | dec | 13 |

Owner: Reinsurance team.
