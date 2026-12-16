# Baltic1Fleet Premium

The baltic1fleet premium is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic1fleet premium records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| fleet ref | str | 12 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| container count | int | 5 |
| line count | int | 5 |
| lien flag | bool | 1 |
| country code | code | 2 |
| cargo class | code | 4 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| peril code | code | 4 |

Owner: Underwriting team.
