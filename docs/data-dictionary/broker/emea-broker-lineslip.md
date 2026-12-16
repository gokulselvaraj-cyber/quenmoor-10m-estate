# Emea Broker Lineslip

Every change to a emea broker lineslip is written to the audit table with the user id and a timestamp.
Finance reconciles the emea broker lineslip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| broker ref | str | 12 |
| insured name | str | 60 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| created ts | ts | 26 |
| lien flag | bool | 1 |

Owner: Underwriting team.
