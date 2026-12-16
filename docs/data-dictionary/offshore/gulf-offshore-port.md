# Gulf Offshore Port

Every change to a gulf offshore port is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf offshore port records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| offshore ref | str | 16 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| created by | str | 12 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
