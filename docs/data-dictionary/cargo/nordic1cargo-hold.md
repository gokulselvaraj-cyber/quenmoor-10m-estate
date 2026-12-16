# Nordic1Cargo Hold

Every change to a nordic1cargo hold is written to the audit table with the user id and a timestamp.
The nightly batch picks up open nordic1cargo hold records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| cargo ref | str | 12 |
| peril code | code | 4 |
| status code | code | 3 |
| quantity | int | 9 |
| insured name | str | 60 |
| currency code | code | 3 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| priority | int | 3 |
| expiry date | date | 8 |

Owner: Reinsurance team.
