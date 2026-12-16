# Gulf Hull Journal

Every change to a gulf hull journal is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf hull journal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| hull ref | str | 10 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| status code | code | 3 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |

Owner: Operations team.
