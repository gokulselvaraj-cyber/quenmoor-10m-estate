# Baltic Marine Ledger

The nightly batch picks up open baltic marine ledger records and carries them into the bordereau extract.
Every change to a baltic marine ledger is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| marine ref | str | 16 |
| currency code | code | 3 |
| country code | code | 2 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| effective date | date | 8 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |

Owner: Operations team.
