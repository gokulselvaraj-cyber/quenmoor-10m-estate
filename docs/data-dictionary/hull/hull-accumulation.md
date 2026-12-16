# Hull Accumulation

The hull accumulation is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open hull accumulation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| hull ref | str | 12 |
| insured name | str | 60 |
| vessel name | str | 40 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| expiry date | date | 8 |
| remarks | str | 120 |
| contact email | str | 80 |

Owner: Underwriting team.
