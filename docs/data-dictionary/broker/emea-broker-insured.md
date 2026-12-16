# Emea Broker Insured

The emea broker insured is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea broker insured records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| broker ref | str | 12 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |

Owner: Operations team.
