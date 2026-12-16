# Iberia1Broker Inspection

The nightly batch picks up open iberia1broker inspection records and carries them into the bordereau extract.
The iberia1broker inspection is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| broker ref | str | 10 |
| quantity | int | 9 |
| sum insured | dec | 15 |
| line count | int | 5 |
| updated ts | ts | 26 |
| port of loading | str | 5 |
| effective date | date | 8 |
| created by | str | 12 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| priority | int | 3 |

Owner: Underwriting team.
