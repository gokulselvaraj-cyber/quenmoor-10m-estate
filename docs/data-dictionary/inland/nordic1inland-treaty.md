# Nordic1Inland Treaty

The nordic1inland treaty is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic1inland treaty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| inland ref | str | 16 |
| effective date | date | 8 |
| priority | int | 3 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| quantity | int | 9 |

Owner: Finance team.
