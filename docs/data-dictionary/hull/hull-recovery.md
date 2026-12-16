# Hull Recovery

The hull recovery is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open hull recovery records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| hull ref | str | 12 |
| status code | code | 3 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| country code | code | 2 |
| broker ref | str | 14 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| priority | int | 3 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |

Owner: Reinsurance team.
