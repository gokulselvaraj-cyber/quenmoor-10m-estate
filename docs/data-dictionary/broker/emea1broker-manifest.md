# Emea1Broker Manifest

The emea1broker manifest is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea1broker manifest is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| broker ref | str | 16 |
| updated ts | ts | 26 |
| line count | int | 5 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| created by | str | 12 |
| peril code | code | 4 |
| vessel name | str | 40 |

Owner: Reinsurance team.
