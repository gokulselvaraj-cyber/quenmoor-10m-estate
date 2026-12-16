# Amer1Broker Invoice

Finance reconciles the amer1broker invoice totals against the ledger at the end of each period.
Every change to a amer1broker invoice is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| broker ref | str | 16 |
| quantity | int | 9 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| expiry date | date | 8 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |

Owner: Underwriting team.
