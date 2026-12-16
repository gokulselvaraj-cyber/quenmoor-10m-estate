# Nordic Project Premium

The nordic project premium is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic project premium records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| project ref | str | 16 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| remarks | str | 120 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| created by | str | 12 |

Owner: Reinsurance team.
