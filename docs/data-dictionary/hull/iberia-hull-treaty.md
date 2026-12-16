# Iberia Hull Treaty

The iberia hull treaty is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia hull treaty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| hull ref | str | 12 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| line count | int | 5 |
| contact email | str | 80 |
| created by | str | 12 |

Owner: Finance team.
