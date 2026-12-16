# Gulf1Fleet Certificate

The nightly batch picks up open gulf1fleet certificate records and carries them into the bordereau extract.
Finance reconciles the gulf1fleet certificate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| fleet ref | str | 12 |
| voyage ref | str | 16 |
| country code | code | 2 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| created by | str | 12 |

Owner: Claims team.
