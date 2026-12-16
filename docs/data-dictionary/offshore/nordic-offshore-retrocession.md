# Nordic Offshore Retrocession

The nightly batch picks up open nordic offshore retrocession records and carries them into the bordereau extract.
The nordic offshore retrocession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| offshore ref | str | 12 |
| port of discharge | str | 5 |
| created by | str | 12 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| container count | int | 5 |
| settlement date | date | 8 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |

Owner: Reinsurance team.
