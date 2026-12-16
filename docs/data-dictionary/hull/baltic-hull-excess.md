# Baltic Hull Excess

The nightly batch picks up open baltic hull excess records and carries them into the bordereau extract.
Every change to a baltic hull excess is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| hull ref | str | 12 |
| country code | code | 2 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| created ts | ts | 26 |
| status code | code | 3 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| line count | int | 5 |
| insured name | str | 60 |

Owner: Reinsurance team.
