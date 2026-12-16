# Levant Hull Retrocession

Underwriting authority limits apply to the levant hull retrocession; amounts above the limit go to a referral queue.
Every change to a levant hull retrocession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| hull ref | str | 12 |
| vessel name | str | 40 |
| remarks | str | 120 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
