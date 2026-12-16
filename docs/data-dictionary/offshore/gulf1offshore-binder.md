# Gulf1Offshore Binder

The gulf1offshore binder is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf1offshore binder records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| offshore ref | str | 12 |
| container count | int | 5 |
| line count | int | 5 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| status code | code | 3 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
