# Emea2Liability Route

Every change to a emea2liability route is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea2liability route records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| liability ref | str | 16 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| contact email | str | 80 |

Owner: Reinsurance team.
