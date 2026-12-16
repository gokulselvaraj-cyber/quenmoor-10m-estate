# Iberia Liability Retrocession

The nightly batch picks up open iberia liability retrocession records and carries them into the bordereau extract.
Every change to a iberia liability retrocession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| liability ref | str | 16 |
| cancelled flag | bool | 1 |
| priority | int | 3 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| peril code | code | 4 |

Owner: Claims team.
