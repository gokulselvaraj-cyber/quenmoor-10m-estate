# Gulf1Hull Audit

The nightly batch picks up open gulf1hull audit records and carries them into the bordereau extract.
Every change to a gulf1hull audit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| hull ref | str | 12 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| status code | code | 3 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
