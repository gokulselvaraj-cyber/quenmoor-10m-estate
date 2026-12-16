# Emea2Broker Quote

Finance reconciles the emea2broker quote totals against the ledger at the end of each period.
Every change to a emea2broker quote is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| broker ref | str | 16 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| status code | code | 3 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| quantity | int | 9 |
| country code | code | 2 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| priority | int | 3 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
