# Apac1Inland Retrocession

The nightly batch picks up open apac1inland retrocession records and carries them into the bordereau extract.
Every change to a apac1inland retrocession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| inland ref | str | 12 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| container count | int | 5 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |

Owner: Operations team.
