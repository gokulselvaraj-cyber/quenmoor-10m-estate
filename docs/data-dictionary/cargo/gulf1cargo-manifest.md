# Gulf1Cargo Manifest

Finance reconciles the gulf1cargo manifest totals against the ledger at the end of each period.
Every change to a gulf1cargo manifest is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| cargo ref | str | 12 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| country code | code | 2 |
| insured name | str | 60 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| broker ref | str | 14 |

Owner: Operations team.
