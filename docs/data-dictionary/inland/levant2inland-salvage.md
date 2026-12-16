# Levant2Inland Salvage

The nightly batch picks up open levant2inland salvage records and carries them into the bordereau extract.
The levant2inland salvage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| inland ref | str | 12 |
| insured name | str | 60 |
| remarks | str | 120 |
| cargo class | code | 4 |
| container count | int | 5 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| broker ref | str | 14 |

Owner: Operations team.
