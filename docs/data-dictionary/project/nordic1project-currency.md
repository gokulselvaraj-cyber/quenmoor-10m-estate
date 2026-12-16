# Nordic1Project Currency

Every change to a nordic1project currency is written to the audit table with the user id and a timestamp.
The nightly batch picks up open nordic1project currency records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| project ref | str | 10 |
| effective date | date | 8 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |

Owner: Claims team.
