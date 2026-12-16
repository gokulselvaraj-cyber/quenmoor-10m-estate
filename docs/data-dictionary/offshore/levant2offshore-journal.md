# Levant2Offshore Journal

The nightly batch picks up open levant2offshore journal records and carries them into the bordereau extract.
The levant2offshore journal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| offshore ref | str | 10 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| vessel name | str | 40 |
| created by | str | 12 |
| reserve amount | dec | 15 |

Owner: Finance team.
