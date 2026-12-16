# Nordic1Offshore Rate

Every change to a nordic1offshore rate is written to the audit table with the user id and a timestamp.
The nightly batch picks up open nordic1offshore rate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| offshore ref | str | 12 |
| voyage ref | str | 16 |
| priority | int | 3 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |

Owner: Claims team.
