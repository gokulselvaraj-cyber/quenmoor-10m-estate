# Levant2Fleet Invoice

The nightly batch picks up open levant2fleet invoice records and carries them into the bordereau extract.
Every change to a levant2fleet invoice is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| fleet ref | str | 16 |
| settlement date | date | 8 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| priority | int | 3 |
| line count | int | 5 |
| voyage ref | str | 16 |
| remarks | str | 120 |

Owner: Operations team.
