# Levant Fleet Cancellation

The nightly batch picks up open levant fleet cancellation records and carries them into the bordereau extract.
Every change to a levant fleet cancellation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| fleet ref | str | 10 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| remarks | str | 120 |
| line count | int | 5 |
| rate pct | dec | 7 |

Owner: Claims team.
