# Baltic1Fleet Reserve

The baltic1fleet reserve is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic1fleet reserve records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| fleet ref | str | 12 |
| approved flag | bool | 1 |
| broker ref | str | 14 |
| status code | code | 3 |
| country code | code | 2 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
