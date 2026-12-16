# Emea2Storage Exclusion

Underwriting authority limits apply to the emea2storage exclusion; amounts above the limit go to a referral queue.
Every change to a emea2storage exclusion is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| storage ref | str | 16 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| treaty ref | str | 12 |

Owner: Finance team.
