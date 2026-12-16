# Amer1Project Exclusion

Every change to a amer1project exclusion is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer1project exclusion; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| project ref | str | 12 |
| lien flag | bool | 1 |
| line count | int | 5 |
| rate pct | dec | 7 |
| country code | code | 2 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |

Owner: Claims team.
