# Baltic1Offshore Lineslip

Every change to a baltic1offshore lineslip is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic1offshore lineslip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| offshore ref | str | 10 |
| peril code | code | 4 |
| priority | int | 3 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| remarks | str | 120 |
| vessel name | str | 40 |

Owner: Underwriting team.
