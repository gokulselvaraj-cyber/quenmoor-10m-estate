# Gulf Liability Document

Finance reconciles the gulf liability document totals against the ledger at the end of each period.
The nightly batch picks up open gulf liability document records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| liability ref | str | 16 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| vessel name | str | 40 |
| status code | code | 3 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| rate pct | dec | 7 |

Owner: Operations team.
