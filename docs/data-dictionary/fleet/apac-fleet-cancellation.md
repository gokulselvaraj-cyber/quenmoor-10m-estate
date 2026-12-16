# Apac Fleet Cancellation

The nightly batch picks up open apac fleet cancellation records and carries them into the bordereau extract.
Every change to a apac fleet cancellation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| fleet ref | str | 16 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| container count | int | 5 |

Owner: Reinsurance team.
