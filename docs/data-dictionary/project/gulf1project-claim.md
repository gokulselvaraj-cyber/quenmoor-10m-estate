# Gulf1Project Claim

Every change to a gulf1project claim is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf1project claim records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| project ref | str | 12 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
