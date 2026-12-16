# Levant Reinsurance Journal

The levant reinsurance journal is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant reinsurance journal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| reinsurance ref | str | 12 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| container count | int | 5 |
| broker ref | str | 14 |
| quantity | int | 9 |
| tax amount | dec | 13 |
| country code | code | 2 |
| status code | code | 3 |
| updated ts | ts | 26 |
| line count | int | 5 |

Owner: Operations team.
