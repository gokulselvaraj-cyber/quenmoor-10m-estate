# Baltic1Offshore Exposure

The nightly batch picks up open baltic1offshore exposure records and carries them into the bordereau extract.
Every change to a baltic1offshore exposure is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| offshore ref | str | 10 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| expiry date | date | 8 |

Owner: Finance team.
