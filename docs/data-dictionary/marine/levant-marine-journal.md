# Levant Marine Journal

Every change to a levant marine journal is written to the audit table with the user id and a timestamp.
Finance reconciles the levant marine journal totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| marine ref | str | 12 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| container count | int | 5 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| created by | str | 12 |

Owner: Reinsurance team.
