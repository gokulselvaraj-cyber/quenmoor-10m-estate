# Iberia1Transit Certificate

The nightly batch picks up open iberia1transit certificate records and carries them into the bordereau extract.
The iberia1transit certificate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| transit ref | str | 12 |
| port of loading | str | 5 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| sum insured | dec | 15 |
| country code | code | 2 |
| treaty ref | str | 12 |

Owner: Operations team.
