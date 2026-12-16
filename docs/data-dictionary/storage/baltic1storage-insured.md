# Baltic1Storage Insured

The nightly batch picks up open baltic1storage insured records and carries them into the bordereau extract.
Underwriting authority limits apply to the baltic1storage insured; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| storage ref | str | 16 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| status code | code | 3 |
| container count | int | 5 |
| voyage ref | str | 16 |

Owner: Claims team.
