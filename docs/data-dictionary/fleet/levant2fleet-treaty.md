# Levant2Fleet Treaty

The nightly batch picks up open levant2fleet treaty records and carries them into the bordereau extract.
The levant2fleet treaty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| fleet ref | str | 10 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| status code | code | 3 |
| contact email | str | 80 |
| insured name | str | 60 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| container count | int | 5 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |

Owner: Operations team.
