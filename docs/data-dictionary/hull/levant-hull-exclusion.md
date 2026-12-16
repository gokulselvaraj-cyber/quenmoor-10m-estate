# Levant Hull Exclusion

Underwriting authority limits apply to the levant hull exclusion; amounts above the limit go to a referral queue.
Every change to a levant hull exclusion is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| hull ref | str | 10 |
| line count | int | 5 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |

Owner: Reinsurance team.
