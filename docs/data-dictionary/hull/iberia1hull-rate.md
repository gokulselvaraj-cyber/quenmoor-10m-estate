# Iberia1Hull Rate

The nightly batch picks up open iberia1hull rate records and carries them into the bordereau extract.
The iberia1hull rate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| hull ref | str | 10 |
| created ts | ts | 26 |
| contact email | str | 80 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| peril code | code | 4 |
| expiry date | date | 8 |

Owner: Operations team.
