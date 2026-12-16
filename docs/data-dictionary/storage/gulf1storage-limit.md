# Gulf1Storage Limit

Every change to a gulf1storage limit is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf1storage limit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| storage ref | str | 10 |
| treaty ref | str | 12 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| created by | str | 12 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| vessel name | str | 40 |

Owner: Operations team.
