# Amer Broker Exclusion

Every change to a amer broker exclusion is written to the audit table with the user id and a timestamp.
Every change to a amer broker exclusion is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| broker ref | str | 16 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| contact email | str | 80 |
| created ts | ts | 26 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| created by | str | 12 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| expiry date | date | 8 |

Owner: Underwriting team.
