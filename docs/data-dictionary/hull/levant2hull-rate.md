# Levant2Hull Rate

Every change to a levant2hull rate is written to the audit table with the user id and a timestamp.
The nightly batch picks up open levant2hull rate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| hull ref | str | 12 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| port of discharge | str | 5 |
| container count | int | 5 |
| created by | str | 12 |

Owner: Claims team.
