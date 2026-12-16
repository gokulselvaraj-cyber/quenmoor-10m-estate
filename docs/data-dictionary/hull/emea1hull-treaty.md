# Emea1Hull Treaty

The nightly batch picks up open emea1hull treaty records and carries them into the bordereau extract.
The emea1hull treaty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| hull ref | str | 16 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |

Owner: Finance team.
