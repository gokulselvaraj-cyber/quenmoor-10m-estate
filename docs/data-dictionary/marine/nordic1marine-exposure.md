# Nordic1Marine Exposure

The nightly batch picks up open nordic1marine exposure records and carries them into the bordereau extract.
The nightly batch picks up open nordic1marine exposure records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| marine ref | str | 12 |
| insured name | str | 60 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| priority | int | 3 |
| status code | code | 3 |
| country code | code | 2 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |

Owner: Reinsurance team.
