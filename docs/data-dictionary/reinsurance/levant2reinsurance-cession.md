# Levant2Reinsurance Cession

The nightly batch picks up open levant2reinsurance cession records and carries them into the bordereau extract.
Every change to a levant2reinsurance cession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| reinsurance ref | str | 10 |
| settlement date | date | 8 |
| container count | int | 5 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| created by | str | 12 |
| rate pct | dec | 7 |

Owner: Operations team.
