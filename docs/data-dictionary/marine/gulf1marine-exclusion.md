# Gulf1Marine Exclusion

Every change to a gulf1marine exclusion is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the gulf1marine exclusion; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| marine ref | str | 16 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| expiry date | date | 8 |
| settlement date | date | 8 |
| container count | int | 5 |
| contact email | str | 80 |
| created by | str | 12 |
| rate pct | dec | 7 |
| country code | code | 2 |
| updated ts | ts | 26 |
| line count | int | 5 |

Owner: Claims team.
