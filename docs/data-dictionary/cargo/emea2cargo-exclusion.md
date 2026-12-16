# Emea2Cargo Exclusion

The emea2cargo exclusion is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea2cargo exclusion; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| cargo ref | str | 12 |
| port of discharge | str | 5 |
| line count | int | 5 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| country code | code | 2 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| created by | str | 12 |

Owner: Underwriting team.
