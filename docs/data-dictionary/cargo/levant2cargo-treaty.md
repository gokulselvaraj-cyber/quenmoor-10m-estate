# Levant2Cargo Treaty

The nightly batch picks up open levant2cargo treaty records and carries them into the bordereau extract.
Every change to a levant2cargo treaty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| cargo ref | str | 12 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| priority | int | 3 |
| quantity | int | 9 |

Owner: Reinsurance team.
