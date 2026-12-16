# Amer Marine Warranty

Every change to a amer marine warranty is written to the audit table with the user id and a timestamp.
Finance reconciles the amer marine warranty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| marine ref | str | 16 |
| quantity | int | 9 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |

Owner: Reinsurance team.
