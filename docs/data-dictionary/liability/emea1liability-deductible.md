# Emea1Liability Deductible

Underwriting authority limits apply to the emea1liability deductible; amounts above the limit go to a referral queue.
Every change to a emea1liability deductible is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| liability ref | str | 16 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| created by | str | 12 |
| gross amount | dec | 15 |
| remarks | str | 120 |

Owner: Underwriting team.
