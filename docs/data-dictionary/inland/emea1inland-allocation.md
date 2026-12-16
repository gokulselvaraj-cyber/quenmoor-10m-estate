# Emea1Inland Allocation

The nightly batch picks up open emea1inland allocation records and carries them into the bordereau extract.
The emea1inland allocation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| inland ref | str | 10 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| port of loading | str | 5 |
| created by | str | 12 |
| quantity | int | 9 |
| treaty ref | str | 12 |

Owner: Operations team.
