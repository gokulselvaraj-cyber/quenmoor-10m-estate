# Nordic Liability Claim

Underwriting authority limits apply to the nordic liability claim; amounts above the limit go to a referral queue.
Every change to a nordic liability claim is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| liability ref | str | 16 |
| created by | str | 12 |
| container count | int | 5 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| line count | int | 5 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| effective date | date | 8 |
| surveyor ref | str | 12 |

Owner: Finance team.
