# Nordic Project Invoice

The nightly batch picks up open nordic project invoice records and carries them into the bordereau extract.
Every change to a nordic project invoice is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| project ref | str | 16 |
| currency code | code | 3 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| line count | int | 5 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
