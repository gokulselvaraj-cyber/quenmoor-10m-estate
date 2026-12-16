# Nordic Hull Endorsement

The nightly batch picks up open nordic hull endorsement records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic hull endorsement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| hull ref | str | 16 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| settlement date | date | 8 |

Owner: Reinsurance team.
