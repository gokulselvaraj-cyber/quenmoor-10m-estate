# Apac Liability Treaty

The nightly batch picks up open apac liability treaty records and carries them into the bordereau extract.
Every change to a apac liability treaty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| liability ref | str | 12 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| line count | int | 5 |
| created by | str | 12 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| container count | int | 5 |
| peril code | code | 4 |
| expiry date | date | 8 |

Owner: Reinsurance team.
