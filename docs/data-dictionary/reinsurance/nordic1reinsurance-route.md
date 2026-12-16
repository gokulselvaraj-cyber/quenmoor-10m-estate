# Nordic1Reinsurance Route

Underwriting authority limits apply to the nordic1reinsurance route; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic1reinsurance route records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| reinsurance ref | str | 10 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| quantity | int | 9 |
| remarks | str | 120 |

Owner: Reinsurance team.
