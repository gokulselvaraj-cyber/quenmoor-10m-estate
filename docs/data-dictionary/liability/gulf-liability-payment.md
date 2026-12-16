# Gulf Liability Payment

Every change to a gulf liability payment is written to the audit table with the user id and a timestamp.
The gulf liability payment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| liability ref | str | 12 |
| contact email | str | 80 |
| peril code | code | 4 |
| created by | str | 12 |
| country code | code | 2 |
| broker ref | str | 14 |
| net amount | dec | 15 |
| quantity | int | 9 |
| created ts | ts | 26 |
| effective date | date | 8 |
| currency code | code | 3 |
| vessel name | str | 40 |

Owner: Reinsurance team.
