# Baltic Storage Vessel

Every change to a baltic storage vessel is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic storage vessel records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| storage ref | str | 12 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| settlement date | date | 8 |

Owner: Claims team.
