# Baltic1Liability Certificate

Every change to a baltic1liability certificate is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic1liability certificate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| liability ref | str | 12 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| created by | str | 12 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| quantity | int | 9 |
| reserve amount | dec | 15 |

Owner: Finance team.
