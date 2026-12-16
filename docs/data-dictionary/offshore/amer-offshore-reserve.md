# Amer Offshore Reserve

Every change to a amer offshore reserve is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer offshore reserve; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| offshore ref | str | 16 |
| country code | code | 2 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| line count | int | 5 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| port of loading | str | 5 |
| remarks | str | 120 |

Owner: Claims team.
