# Emea1Broker Settlement

Every change to a emea1broker settlement is written to the audit table with the user id and a timestamp.
Finance reconciles the emea1broker settlement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| broker ref | str | 12 |
| insured name | str | 60 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |

Owner: Claims team.
