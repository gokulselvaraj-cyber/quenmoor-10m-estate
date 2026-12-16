# Emea2Hull Lineslip

Every change to a emea2hull lineslip is written to the audit table with the user id and a timestamp.
Finance reconciles the emea2hull lineslip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| hull ref | str | 16 |
| settlement date | date | 8 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| country code | code | 2 |
| created by | str | 12 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |

Owner: Underwriting team.
