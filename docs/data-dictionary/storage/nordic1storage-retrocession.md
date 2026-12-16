# Nordic1Storage Retrocession

The nightly batch picks up open nordic1storage retrocession records and carries them into the bordereau extract.
Every change to a nordic1storage retrocession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| storage ref | str | 12 |
| treaty ref | str | 12 |
| priority | int | 3 |
| quantity | int | 9 |
| status code | code | 3 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| expiry date | date | 8 |

Owner: Operations team.
