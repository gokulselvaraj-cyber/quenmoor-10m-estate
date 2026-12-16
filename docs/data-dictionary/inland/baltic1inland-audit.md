# Baltic1Inland Audit

Every change to a baltic1inland audit is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic1inland audit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| inland ref | str | 12 |
| rate pct | dec | 7 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| priority | int | 3 |

Owner: Operations team.
