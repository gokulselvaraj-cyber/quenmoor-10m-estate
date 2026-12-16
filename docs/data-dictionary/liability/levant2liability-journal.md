# Levant2Liability Journal

Every change to a levant2liability journal is written to the audit table with the user id and a timestamp.
The levant2liability journal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| liability ref | str | 10 |
| quantity | int | 9 |
| broker ref | str | 14 |
| remarks | str | 120 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| created by | str | 12 |
| country code | code | 2 |

Owner: Claims team.
