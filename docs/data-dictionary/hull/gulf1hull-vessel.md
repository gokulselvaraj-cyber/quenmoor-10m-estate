# Gulf1Hull Vessel

The nightly batch picks up open gulf1hull vessel records and carries them into the bordereau extract.
Every change to a gulf1hull vessel is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| hull ref | str | 16 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| contact email | str | 80 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
