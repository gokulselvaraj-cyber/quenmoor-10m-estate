# Nordic Liability Binder

Finance reconciles the nordic liability binder totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic liability binder; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| liability ref | str | 10 |
| vessel name | str | 40 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| broker ref | str | 14 |

Owner: Underwriting team.
