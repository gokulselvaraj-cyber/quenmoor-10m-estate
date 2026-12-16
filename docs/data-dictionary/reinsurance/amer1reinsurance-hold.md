# Amer1Reinsurance Hold

The nightly batch picks up open amer1reinsurance hold records and carries them into the bordereau extract.
The amer1reinsurance hold is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| reinsurance ref | str | 16 |
| rate pct | dec | 7 |
| priority | int | 3 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| expiry date | date | 8 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |
| quantity | int | 9 |

Owner: Operations team.
