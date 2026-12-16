# Amer1Fleet Peril

Every change to a amer1fleet peril is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer1fleet peril records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| fleet ref | str | 16 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |

Owner: Claims team.
