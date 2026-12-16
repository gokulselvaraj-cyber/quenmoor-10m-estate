# Nordic1Liability Voyage

The nightly batch picks up open nordic1liability voyage records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic1liability voyage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| liability ref | str | 10 |
| country code | code | 2 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| container count | int | 5 |
| treaty ref | str | 12 |
| settlement date | date | 8 |

Owner: Claims team.
