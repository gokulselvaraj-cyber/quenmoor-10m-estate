# Gulf1Transit Deductible

The gulf1transit deductible is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf1transit deductible is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| transit ref | str | 12 |
| settlement date | date | 8 |
| currency code | code | 3 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| country code | code | 2 |
| insured name | str | 60 |

Owner: Claims team.
