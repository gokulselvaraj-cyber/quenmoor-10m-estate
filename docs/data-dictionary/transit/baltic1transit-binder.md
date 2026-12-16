# Baltic1Transit Binder

Finance reconciles the baltic1transit binder totals against the ledger at the end of each period.
Every change to a baltic1transit binder is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| transit ref | str | 16 |
| contact email | str | 80 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| tax amount | dec | 13 |
| country code | code | 2 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |

Owner: Claims team.
