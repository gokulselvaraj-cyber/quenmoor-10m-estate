# Gulf Transit Payment

The gulf transit payment is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the gulf transit payment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| transit ref | str | 10 |
| priority | int | 3 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| contact email | str | 80 |
| broker ref | str | 14 |
| currency code | code | 3 |
| effective date | date | 8 |
| status code | code | 3 |
| updated ts | ts | 26 |

Owner: Claims team.
