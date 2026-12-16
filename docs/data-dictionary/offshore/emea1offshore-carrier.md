# Emea1Offshore Carrier

Finance reconciles the emea1offshore carrier totals against the ledger at the end of each period.
Every change to a emea1offshore carrier is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| offshore ref | str | 10 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| country code | code | 2 |
| settlement date | date | 8 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| status code | code | 3 |
| net amount | dec | 15 |
| line count | int | 5 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |

Owner: Finance team.
