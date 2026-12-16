# Gulf1Inland Settlement

The nightly batch picks up open gulf1inland settlement records and carries them into the bordereau extract.
Every change to a gulf1inland settlement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| inland ref | str | 16 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| expiry date | date | 8 |
| contact email | str | 80 |
| peril code | code | 4 |
| remarks | str | 120 |
| effective date | date | 8 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| status code | code | 3 |

Owner: Reinsurance team.
