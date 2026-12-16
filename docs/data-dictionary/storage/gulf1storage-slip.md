# Gulf1Storage Slip

Every change to a gulf1storage slip is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf1storage slip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| storage ref | str | 16 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| remarks | str | 120 |
| created ts | ts | 26 |
| effective date | date | 8 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
