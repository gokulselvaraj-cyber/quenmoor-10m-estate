# Nordic1Storage Endorsement

The nightly batch picks up open nordic1storage endorsement records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic1storage endorsement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| storage ref | str | 16 |
| expiry date | date | 8 |
| peril code | code | 4 |
| quantity | int | 9 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |

Owner: Claims team.
