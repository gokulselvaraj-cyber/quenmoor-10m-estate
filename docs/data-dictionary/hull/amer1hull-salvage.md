# Amer1Hull Salvage

The nightly batch picks up open amer1hull salvage records and carries them into the bordereau extract.
The amer1hull salvage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| hull ref | str | 16 |
| approved flag | bool | 1 |
| country code | code | 2 |
| vessel name | str | 40 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| priority | int | 3 |

Owner: Underwriting team.
