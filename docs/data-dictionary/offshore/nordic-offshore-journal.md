# Nordic Offshore Journal

Underwriting authority limits apply to the nordic offshore journal; amounts above the limit go to a referral queue.
The nordic offshore journal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| offshore ref | str | 12 |
| peril code | code | 4 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| broker ref | str | 14 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| country code | code | 2 |
| status code | code | 3 |
| vessel name | str | 40 |
| effective date | date | 8 |
| currency code | code | 3 |
| voyage ref | str | 16 |

Owner: Operations team.
