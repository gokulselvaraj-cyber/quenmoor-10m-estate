# Baltic1Hull Cession

The nightly batch picks up open baltic1hull cession records and carries them into the bordereau extract.
Underwriting authority limits apply to the baltic1hull cession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| hull ref | str | 12 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| remarks | str | 120 |

Owner: Finance team.
