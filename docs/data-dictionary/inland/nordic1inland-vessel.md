# Nordic1Inland Vessel

Every change to a nordic1inland vessel is written to the audit table with the user id and a timestamp.
The nightly batch picks up open nordic1inland vessel records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| inland ref | str | 16 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| settlement date | date | 8 |

Owner: Underwriting team.
