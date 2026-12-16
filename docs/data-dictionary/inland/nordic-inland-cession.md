# Nordic Inland Cession

The nightly batch picks up open nordic inland cession records and carries them into the bordereau extract.
The nightly batch picks up open nordic inland cession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| inland ref | str | 16 |
| status code | code | 3 |
| priority | int | 3 |
| country code | code | 2 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| container count | int | 5 |
| broker ref | str | 14 |
| lien flag | bool | 1 |

Owner: Operations team.
