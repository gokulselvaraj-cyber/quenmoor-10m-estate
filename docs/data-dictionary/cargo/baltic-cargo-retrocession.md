# Baltic Cargo Retrocession

The baltic cargo retrocession is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the baltic cargo retrocession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| cargo ref | str | 16 |
| quantity | int | 9 |
| vessel name | str | 40 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| approved flag | bool | 1 |

Owner: Finance team.
