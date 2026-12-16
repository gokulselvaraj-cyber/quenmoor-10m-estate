# Levant Marine Lineslip

The nightly batch picks up open levant marine lineslip records and carries them into the bordereau extract.
The levant marine lineslip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| marine ref | str | 12 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |
| country code | code | 2 |
| container count | int | 5 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| approved flag | bool | 1 |

Owner: Finance team.
