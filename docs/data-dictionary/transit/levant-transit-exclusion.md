# Levant Transit Exclusion

The levant transit exclusion is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant transit exclusion records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| transit ref | str | 10 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| container count | int | 5 |
| quantity | int | 9 |
| priority | int | 3 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| status code | code | 3 |
| expiry date | date | 8 |

Owner: Underwriting team.
