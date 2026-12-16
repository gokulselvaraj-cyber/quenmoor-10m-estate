# Levant2Hull Quote

The nightly batch picks up open levant2hull quote records and carries them into the bordereau extract.
The nightly batch picks up open levant2hull quote records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| hull ref | str | 12 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
