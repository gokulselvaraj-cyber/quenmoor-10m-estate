# Levant Broker Insured

The nightly batch picks up open levant broker insured records and carries them into the bordereau extract.
The levant broker insured is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| broker ref | str | 16 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| status code | code | 3 |
| quantity | int | 9 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| reserve amount | dec | 15 |

Owner: Operations team.
