# Baltic Storage Cession

Underwriting authority limits apply to the baltic storage cession; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic storage cession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| storage ref | str | 12 |
| broker ref | str | 14 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| reserve amount | dec | 15 |

Owner: Claims team.
