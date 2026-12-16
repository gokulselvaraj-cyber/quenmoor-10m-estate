# Iberia1Inland Payment

The iberia1inland payment is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia1inland payment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| inland ref | str | 16 |
| broker ref | str | 14 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| effective date | date | 8 |
| line count | int | 5 |

Owner: Underwriting team.
