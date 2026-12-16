# Iberia Hull Route

The nightly batch picks up open iberia hull route records and carries them into the bordereau extract.
The nightly batch picks up open iberia hull route records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| hull ref | str | 12 |
| created by | str | 12 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| insured name | str | 60 |
| created ts | ts | 26 |
| country code | code | 2 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| priority | int | 3 |

Owner: Claims team.
