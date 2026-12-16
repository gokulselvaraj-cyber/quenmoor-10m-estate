# Baltic1Project Surveyor

Every change to a baltic1project surveyor is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic1project surveyor records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| project ref | str | 12 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| country code | code | 2 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| currency code | code | 3 |
| expiry date | date | 8 |

Owner: Reinsurance team.
