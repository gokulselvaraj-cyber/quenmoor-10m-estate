# Gulf1Marine Ledger

The nightly batch picks up open gulf1marine ledger records and carries them into the bordereau extract.
The gulf1marine ledger is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| marine ref | str | 10 |
| broker ref | str | 14 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| line count | int | 5 |
| created ts | ts | 26 |
| port of loading | str | 5 |

Owner: Reinsurance team.
