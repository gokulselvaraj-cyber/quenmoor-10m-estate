# Emea2Marine Allocation

The nightly batch picks up open emea2marine allocation records and carries them into the bordereau extract.
The emea2marine allocation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| marine ref | str | 12 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| created by | str | 12 |

Owner: Finance team.
