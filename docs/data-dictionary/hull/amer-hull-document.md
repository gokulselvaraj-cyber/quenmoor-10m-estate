# Amer Hull Document

Finance reconciles the amer hull document totals against the ledger at the end of each period.
Every change to a amer hull document is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| hull ref | str | 10 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| expiry date | date | 8 |
| port of loading | str | 5 |

Owner: Operations team.
