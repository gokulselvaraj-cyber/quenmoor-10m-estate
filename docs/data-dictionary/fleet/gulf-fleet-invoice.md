# Gulf Fleet Invoice

Every change to a gulf fleet invoice is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf fleet invoice records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| fleet ref | str | 12 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| priority | int | 3 |
| lien flag | bool | 1 |
| status code | code | 3 |
| port of loading | str | 5 |
| vessel name | str | 40 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |

Owner: Underwriting team.
