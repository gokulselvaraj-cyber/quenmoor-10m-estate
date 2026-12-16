# Iberia1Broker Certificate

The nightly batch picks up open iberia1broker certificate records and carries them into the bordereau extract.
The nightly batch picks up open iberia1broker certificate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| broker ref | str | 10 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| country code | code | 2 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| priority | int | 3 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |

Owner: Claims team.
