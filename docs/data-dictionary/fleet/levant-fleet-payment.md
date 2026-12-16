# Levant Fleet Payment

The levant fleet payment is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant fleet payment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| fleet ref | str | 16 |
| created by | str | 12 |
| insured name | str | 60 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| peril code | code | 4 |

Owner: Claims team.
