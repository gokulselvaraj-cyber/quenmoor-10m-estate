# Levant2Transit Salvage

The nightly batch picks up open levant2transit salvage records and carries them into the bordereau extract.
The nightly batch picks up open levant2transit salvage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| transit ref | str | 10 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| broker ref | str | 14 |
| net amount | dec | 15 |

Owner: Claims team.
