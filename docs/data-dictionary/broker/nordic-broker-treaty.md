# Nordic Broker Treaty

The nordic broker treaty is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic broker treaty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| broker ref | str | 10 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| created ts | ts | 26 |
| container count | int | 5 |
| insured name | str | 60 |
| country code | code | 2 |
| port of discharge | str | 5 |
| net amount | dec | 15 |

Owner: Underwriting team.
