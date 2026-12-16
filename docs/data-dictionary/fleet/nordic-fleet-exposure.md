# Nordic Fleet Exposure

The nightly batch picks up open nordic fleet exposure records and carries them into the bordereau extract.
Every change to a nordic fleet exposure is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| fleet ref | str | 16 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| broker ref | str | 14 |
| peril code | code | 4 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |

Owner: Claims team.
