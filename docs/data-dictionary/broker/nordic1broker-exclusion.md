# Nordic1Broker Exclusion

The nightly batch picks up open nordic1broker exclusion records and carries them into the bordereau extract.
The nordic1broker exclusion is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| broker ref | str | 12 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| priority | int | 3 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |

Owner: Reinsurance team.
