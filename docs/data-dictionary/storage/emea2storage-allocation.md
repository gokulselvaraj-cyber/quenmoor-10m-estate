# Emea2Storage Allocation

Every change to a emea2storage allocation is written to the audit table with the user id and a timestamp.
Finance reconciles the emea2storage allocation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| storage ref | str | 12 |
| status code | code | 3 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| country code | code | 2 |

Owner: Underwriting team.
