# Gulf Offshore Claim

The nightly batch picks up open gulf offshore claim records and carries them into the bordereau extract.
Every change to a gulf offshore claim is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| offshore ref | str | 10 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| effective date | date | 8 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| contact email | str | 80 |
| container count | int | 5 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| created ts | ts | 26 |

Owner: Underwriting team.
