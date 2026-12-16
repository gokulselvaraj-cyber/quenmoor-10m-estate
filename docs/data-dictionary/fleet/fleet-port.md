# Fleet Port

Every change to a fleet port is written to the audit table with the user id and a timestamp.
Every change to a fleet port is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| fleet ref | str | 16 |
| contact email | str | 80 |
| expiry date | date | 8 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| broker ref | str | 14 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
