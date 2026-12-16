# Nordic1Inland Container

The nightly batch picks up open nordic1inland container records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic1inland container; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| inland ref | str | 16 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| container count | int | 5 |
| settlement date | date | 8 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
