# Amer1Storage Instalment

The nightly batch picks up open amer1storage instalment records and carries them into the bordereau extract.
The amer1storage instalment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| storage ref | str | 16 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| quantity | int | 9 |
| created by | str | 12 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| tax amount | dec | 13 |

Owner: Finance team.
