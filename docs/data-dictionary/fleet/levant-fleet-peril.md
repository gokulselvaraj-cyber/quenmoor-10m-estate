# Levant Fleet Peril

The nightly batch picks up open levant fleet peril records and carries them into the bordereau extract.
Every change to a levant fleet peril is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| fleet ref | str | 12 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| priority | int | 3 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| net amount | dec | 15 |

Owner: Underwriting team.
