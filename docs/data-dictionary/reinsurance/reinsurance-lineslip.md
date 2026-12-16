# Reinsurance Lineslip

The nightly batch picks up open reinsurance lineslip records and carries them into the bordereau extract.
Every change to a reinsurance lineslip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| reinsurance ref | str | 12 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| priority | int | 3 |
| created ts | ts | 26 |
| line count | int | 5 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| country code | code | 2 |
| surveyor ref | str | 12 |

Owner: Operations team.
