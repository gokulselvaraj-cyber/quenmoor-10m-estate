# Emea1Marine Condition

Every change to a emea1marine condition is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea1marine condition; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| marine ref | str | 12 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| quantity | int | 9 |
| broker ref | str | 14 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| country code | code | 2 |

Owner: Underwriting team.
