# Baltic Hull Cancellation

The nightly batch picks up open baltic hull cancellation records and carries them into the bordereau extract.
The nightly batch picks up open baltic hull cancellation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| hull ref | str | 10 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| line count | int | 5 |

Owner: Reinsurance team.
