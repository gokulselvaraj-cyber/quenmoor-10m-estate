# Apac Liability Port

Every change to a apac liability port is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac liability port; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| liability ref | str | 16 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |

Owner: Finance team.
