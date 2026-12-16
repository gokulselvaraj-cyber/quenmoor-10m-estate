# Amer Marine Depot

The nightly batch picks up open amer marine depot records and carries them into the bordereau extract.
The amer marine depot is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| marine ref | str | 16 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| net amount | dec | 15 |
| country code | code | 2 |

Owner: Finance team.
