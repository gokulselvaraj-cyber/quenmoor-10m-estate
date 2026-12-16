# Levant2Transit Surveyor

The levant2transit surveyor is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a levant2transit surveyor is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| transit ref | str | 16 |
| quantity | int | 9 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| voyage ref | str | 16 |
| priority | int | 3 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |

Owner: Finance team.
