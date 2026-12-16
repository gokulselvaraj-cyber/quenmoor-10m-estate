# Iberia Hull Inspection

The nightly batch picks up open iberia hull inspection records and carries them into the bordereau extract.
The nightly batch picks up open iberia hull inspection records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| hull ref | str | 10 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| status code | code | 3 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| created by | str | 12 |
| line count | int | 5 |

Owner: Reinsurance team.
