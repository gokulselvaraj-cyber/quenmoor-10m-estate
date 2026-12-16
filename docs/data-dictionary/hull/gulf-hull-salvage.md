# Gulf Hull Salvage

Every change to a gulf hull salvage is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf hull salvage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| hull ref | str | 12 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| remarks | str | 120 |

Owner: Underwriting team.
