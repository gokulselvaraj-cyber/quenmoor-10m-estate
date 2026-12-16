# Emea1Broker Binder

Underwriting authority limits apply to the emea1broker binder; amounts above the limit go to a referral queue.
Every change to a emea1broker binder is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| broker ref | str | 10 |
| vessel name | str | 40 |
| remarks | str | 120 |
| container count | int | 5 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| created by | str | 12 |
| approved flag | bool | 1 |
| status code | code | 3 |

Owner: Finance team.
