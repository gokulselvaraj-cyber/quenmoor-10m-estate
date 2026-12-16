# Emea1Storage Insured

Every change to a emea1storage insured is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea1storage insured; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| storage ref | str | 10 |
| container count | int | 5 |
| updated ts | ts | 26 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| insured name | str | 60 |

Owner: Underwriting team.
