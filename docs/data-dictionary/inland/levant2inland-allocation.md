# Levant2Inland Allocation

The levant2inland allocation is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant2inland allocation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| inland ref | str | 10 |
| expiry date | date | 8 |
| priority | int | 3 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| created by | str | 12 |
| effective date | date | 8 |

Owner: Claims team.
