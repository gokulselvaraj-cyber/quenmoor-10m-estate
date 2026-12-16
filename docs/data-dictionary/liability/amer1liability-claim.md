# Amer1Liability Claim

The nightly batch picks up open amer1liability claim records and carries them into the bordereau extract.
The amer1liability claim is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| liability ref | str | 12 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| quantity | int | 9 |

Owner: Claims team.
