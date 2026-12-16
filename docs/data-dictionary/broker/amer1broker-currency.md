# Amer1Broker Currency

The nightly batch picks up open amer1broker currency records and carries them into the bordereau extract.
The amer1broker currency is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| broker ref | str | 10 |
| gross weight kg | dec | 11 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| quantity | int | 9 |
| created by | str | 12 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
