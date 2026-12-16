# Iberia Inland Coverage

Every change to a iberia inland coverage is written to the audit table with the user id and a timestamp.
The nightly batch picks up open iberia inland coverage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| inland ref | str | 10 |
| effective date | date | 8 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| country code | code | 2 |

Owner: Reinsurance team.
