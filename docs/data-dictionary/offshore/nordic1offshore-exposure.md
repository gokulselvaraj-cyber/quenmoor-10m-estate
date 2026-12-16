# Nordic1Offshore Exposure

Underwriting authority limits apply to the nordic1offshore exposure; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic1offshore exposure records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| offshore ref | str | 16 |
| created by | str | 12 |
| expiry date | date | 8 |
| effective date | date | 8 |
| contact email | str | 80 |
| broker ref | str | 14 |
| line count | int | 5 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |

Owner: Claims team.
