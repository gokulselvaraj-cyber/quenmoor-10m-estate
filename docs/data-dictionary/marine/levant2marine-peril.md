# Levant2Marine Peril

The nightly batch picks up open levant2marine peril records and carries them into the bordereau extract.
Every change to a levant2marine peril is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| marine ref | str | 10 |
| created by | str | 12 |
| quantity | int | 9 |
| expiry date | date | 8 |
| broker ref | str | 14 |
| country code | code | 2 |
| remarks | str | 120 |
| peril code | code | 4 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |

Owner: Claims team.
