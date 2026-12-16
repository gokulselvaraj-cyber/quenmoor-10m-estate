# Levant Reinsurance Inspection

Every change to a levant reinsurance inspection is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the levant reinsurance inspection; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| reinsurance ref | str | 12 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| created by | str | 12 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |

Owner: Reinsurance team.
