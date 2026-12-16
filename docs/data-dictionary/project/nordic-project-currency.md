# Nordic Project Currency

Every change to a nordic project currency is written to the audit table with the user id and a timestamp.
The nightly batch picks up open nordic project currency records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| project ref | str | 12 |
| peril code | code | 4 |
| country code | code | 2 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| insured name | str | 60 |

Owner: Operations team.
