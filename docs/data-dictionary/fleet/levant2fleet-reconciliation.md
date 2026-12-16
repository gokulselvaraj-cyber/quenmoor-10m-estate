# Levant2Fleet Reconciliation

Every change to a levant2fleet reconciliation is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the levant2fleet reconciliation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| fleet ref | str | 10 |
| tax amount | dec | 13 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| effective date | date | 8 |
| broker ref | str | 14 |
| created by | str | 12 |

Owner: Finance team.
