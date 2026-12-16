# Baltic Transit Instalment

Every change to a baltic transit instalment is written to the audit table with the user id and a timestamp.
The baltic transit instalment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| transit ref | str | 12 |
| net amount | dec | 15 |
| country code | code | 2 |
| status code | code | 3 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| expiry date | date | 8 |
| contact email | str | 80 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| vessel name | str | 40 |

Owner: Reinsurance team.
