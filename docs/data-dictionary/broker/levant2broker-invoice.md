# Levant2Broker Invoice

The levant2broker invoice is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a levant2broker invoice is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| broker ref | str | 10 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| contact email | str | 80 |
| peril code | code | 4 |
| country code | code | 2 |
| container count | int | 5 |
| currency code | code | 3 |
| priority | int | 3 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
