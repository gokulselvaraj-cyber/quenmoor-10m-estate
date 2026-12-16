# Baltic Offshore Vessel

The nightly batch picks up open baltic offshore vessel records and carries them into the bordereau extract.
Every change to a baltic offshore vessel is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| offshore ref | str | 16 |
| net amount | dec | 15 |
| created by | str | 12 |
| currency code | code | 3 |
| country code | code | 2 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| line count | int | 5 |
| settlement date | date | 8 |

Owner: Underwriting team.
