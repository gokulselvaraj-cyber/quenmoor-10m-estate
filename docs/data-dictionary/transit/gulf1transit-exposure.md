# Gulf1Transit Exposure

The gulf1transit exposure is created when the broker binds cover and is closed once the final settlement is posted.
The gulf1transit exposure is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| transit ref | str | 12 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| status code | code | 3 |
| country code | code | 2 |
| cargo class | code | 4 |
| gross amount | dec | 15 |

Owner: Underwriting team.
