# Nordic Fleet Tariff

The nordic fleet tariff is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic fleet tariff records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| fleet ref | str | 16 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| remarks | str | 120 |
| currency code | code | 3 |
| created by | str | 12 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| broker ref | str | 14 |

Owner: Underwriting team.
