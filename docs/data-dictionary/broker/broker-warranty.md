# Broker Warranty

The broker warranty is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a broker warranty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| broker ref | str | 10 |
| insured name | str | 60 |
| container count | int | 5 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |

Owner: Reinsurance team.
