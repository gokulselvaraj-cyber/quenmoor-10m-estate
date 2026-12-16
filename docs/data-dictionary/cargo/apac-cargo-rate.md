# Apac Cargo Rate

The nightly batch picks up open apac cargo rate records and carries them into the bordereau extract.
The apac cargo rate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| cargo ref | str | 10 |
| updated ts | ts | 26 |
| status code | code | 3 |
| rate pct | dec | 7 |
| container count | int | 5 |
| country code | code | 2 |
| contact email | str | 80 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |

Owner: Claims team.
