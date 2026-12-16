# Emea2Fleet Allocation

The emea2fleet allocation is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea2fleet allocation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| fleet ref | str | 12 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| status code | code | 3 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| created by | str | 12 |
| currency code | code | 3 |
| tax amount | dec | 13 |

Owner: Underwriting team.
