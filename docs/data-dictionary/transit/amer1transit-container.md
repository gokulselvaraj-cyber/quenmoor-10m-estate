# Amer1Transit Container

Every change to a amer1transit container is written to the audit table with the user id and a timestamp.
Finance reconciles the amer1transit container totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| transit ref | str | 16 |
| settlement date | date | 8 |
| insured name | str | 60 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
