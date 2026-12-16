# Baltic Transit Cancellation

Every change to a baltic transit cancellation is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic transit cancellation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| transit ref | str | 16 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| peril code | code | 4 |
| created by | str | 12 |
| line count | int | 5 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
