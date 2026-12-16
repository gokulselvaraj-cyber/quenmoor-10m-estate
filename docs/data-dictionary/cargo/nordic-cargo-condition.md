# Nordic Cargo Condition

The nordic cargo condition is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic cargo condition records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| cargo ref | str | 10 |
| country code | code | 2 |
| broker ref | str | 14 |
| peril code | code | 4 |
| line count | int | 5 |
| status code | code | 3 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| effective date | date | 8 |

Owner: Operations team.
