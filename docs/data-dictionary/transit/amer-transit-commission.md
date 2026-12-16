# Amer Transit Commission

The amer transit commission is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a amer transit commission is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| transit ref | str | 12 |
| contact email | str | 80 |
| expiry date | date | 8 |
| effective date | date | 8 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| remarks | str | 120 |
| container count | int | 5 |

Owner: Reinsurance team.
