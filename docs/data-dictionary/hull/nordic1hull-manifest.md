# Nordic1Hull Manifest

The nordic1hull manifest is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic1hull manifest records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| hull ref | str | 16 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| quantity | int | 9 |
| expiry date | date | 8 |
| contact email | str | 80 |
| effective date | date | 8 |
| rate pct | dec | 7 |

Owner: Reinsurance team.
