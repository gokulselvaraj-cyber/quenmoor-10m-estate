# Amer1Fleet Statement

Every change to a amer1fleet statement is written to the audit table with the user id and a timestamp.
Finance reconciles the amer1fleet statement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| fleet ref | str | 16 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| line count | int | 5 |
| remarks | str | 120 |
| insured name | str | 60 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| broker ref | str | 14 |
| net amount | dec | 15 |

Owner: Reinsurance team.
