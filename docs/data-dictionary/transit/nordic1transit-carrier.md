# Nordic1Transit Carrier

The nightly batch picks up open nordic1transit carrier records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic1transit carrier; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| transit ref | str | 10 |
| created by | str | 12 |
| treaty ref | str | 12 |
| broker ref | str | 14 |
| remarks | str | 120 |
| expiry date | date | 8 |
| peril code | code | 4 |
| port of loading | str | 5 |
| effective date | date | 8 |
| container count | int | 5 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.
