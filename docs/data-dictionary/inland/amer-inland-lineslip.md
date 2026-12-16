# Amer Inland Lineslip

The amer inland lineslip is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a amer inland lineslip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| inland ref | str | 12 |
| created by | str | 12 |
| sum insured | dec | 15 |
| priority | int | 3 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| status code | code | 3 |
| country code | code | 2 |
| vessel name | str | 40 |
| settlement date | date | 8 |

Owner: Underwriting team.
