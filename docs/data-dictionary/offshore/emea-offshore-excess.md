# Emea Offshore Excess

The emea offshore excess is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea offshore excess records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| offshore ref | str | 12 |
| remarks | str | 120 |
| contact email | str | 80 |
| net amount | dec | 15 |
| country code | code | 2 |
| lien flag | bool | 1 |
| container count | int | 5 |
| line count | int | 5 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |

Owner: Operations team.
