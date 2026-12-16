# Baltic1Marine Instalment

The nightly batch picks up open baltic1marine instalment records and carries them into the bordereau extract.
Every change to a baltic1marine instalment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| marine ref | str | 16 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| insured name | str | 60 |
| currency code | code | 3 |
| line count | int | 5 |
| rate pct | dec | 7 |
| priority | int | 3 |
| voyage ref | str | 16 |

Owner: Reinsurance team.
