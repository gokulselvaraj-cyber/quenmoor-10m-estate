# Gulf Transit Container

Finance reconciles the gulf transit container totals against the ledger at the end of each period.
Every change to a gulf transit container is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| transit ref | str | 12 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| status code | code | 3 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |

Owner: Reinsurance team.
