# Iberia1Broker Retrocession

The iberia1broker retrocession is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia1broker retrocession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| broker ref | str | 12 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| country code | code | 2 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| line count | int | 5 |

Owner: Operations team.
