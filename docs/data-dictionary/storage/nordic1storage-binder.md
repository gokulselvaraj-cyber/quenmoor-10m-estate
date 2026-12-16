# Nordic1Storage Binder

Underwriting authority limits apply to the nordic1storage binder; amounts above the limit go to a referral queue.
Every change to a nordic1storage binder is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| storage ref | str | 10 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| net amount | dec | 15 |

Owner: Operations team.
