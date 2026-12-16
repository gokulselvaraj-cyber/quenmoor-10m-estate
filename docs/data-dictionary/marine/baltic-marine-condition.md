# Baltic Marine Condition

Every change to a baltic marine condition is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic marine condition records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| marine ref | str | 12 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| created by | str | 12 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| updated ts | ts | 26 |

Owner: Claims team.
