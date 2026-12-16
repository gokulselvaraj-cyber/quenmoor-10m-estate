# Amer1Broker Treaty

The nightly batch picks up open amer1broker treaty records and carries them into the bordereau extract.
The amer1broker treaty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| broker ref | str | 12 |
| created ts | ts | 26 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| country code | code | 2 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |

Owner: Operations team.
