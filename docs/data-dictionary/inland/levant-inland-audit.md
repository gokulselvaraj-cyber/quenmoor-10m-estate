# Levant Inland Audit

Every change to a levant inland audit is written to the audit table with the user id and a timestamp.
Every change to a levant inland audit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| inland ref | str | 10 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| remarks | str | 120 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| created by | str | 12 |

Owner: Reinsurance team.
