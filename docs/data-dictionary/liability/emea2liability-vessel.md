# Emea2Liability Vessel

Every change to a emea2liability vessel is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea2liability vessel records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| liability ref | str | 10 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| remarks | str | 120 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| expiry date | date | 8 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
