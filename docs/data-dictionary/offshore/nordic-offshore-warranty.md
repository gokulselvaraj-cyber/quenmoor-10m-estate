# Nordic Offshore Warranty

Underwriting authority limits apply to the nordic offshore warranty; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic offshore warranty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| offshore ref | str | 10 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| quantity | int | 9 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| broker ref | str | 14 |

Owner: Claims team.
