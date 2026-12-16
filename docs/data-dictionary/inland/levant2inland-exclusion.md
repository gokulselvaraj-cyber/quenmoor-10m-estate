# Levant2Inland Exclusion

Underwriting authority limits apply to the levant2inland exclusion; amounts above the limit go to a referral queue.
Every change to a levant2inland exclusion is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| inland ref | str | 10 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| vessel name | str | 40 |
| country code | code | 2 |
| created by | str | 12 |
| container count | int | 5 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |

Owner: Claims team.
