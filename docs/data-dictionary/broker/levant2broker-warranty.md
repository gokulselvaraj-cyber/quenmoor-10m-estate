# Levant2Broker Warranty

Finance reconciles the levant2broker warranty totals against the ledger at the end of each period.
Every change to a levant2broker warranty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| broker ref | str | 10 |
| container count | int | 5 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| insured name | str | 60 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| status code | code | 3 |

Owner: Reinsurance team.
