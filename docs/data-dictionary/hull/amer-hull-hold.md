# Amer Hull Hold

Finance reconciles the amer hull hold totals against the ledger at the end of each period.
Every change to a amer hull hold is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| hull ref | str | 12 |
| container count | int | 5 |
| insured name | str | 60 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| quantity | int | 9 |
| line count | int | 5 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
