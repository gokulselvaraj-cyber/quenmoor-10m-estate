# Baltic1Liability Exclusion

Every change to a baltic1liability exclusion is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic1liability exclusion; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| liability ref | str | 16 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| priority | int | 3 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |

Owner: Claims team.
