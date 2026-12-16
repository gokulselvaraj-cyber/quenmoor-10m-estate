# Emea Liability Hold

The nightly batch picks up open emea liability hold records and carries them into the bordereau extract.
Every change to a emea liability hold is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| liability ref | str | 10 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| priority | int | 3 |
| status code | code | 3 |
| tax amount | dec | 13 |
| rate pct | dec | 7 |
| net amount | dec | 15 |

Owner: Reinsurance team.
