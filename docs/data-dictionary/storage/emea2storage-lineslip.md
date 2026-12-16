# Emea2Storage Lineslip

The nightly batch picks up open emea2storage lineslip records and carries them into the bordereau extract.
The nightly batch picks up open emea2storage lineslip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| storage ref | str | 12 |
| vessel name | str | 40 |
| quantity | int | 9 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| created by | str | 12 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |

Owner: Underwriting team.
