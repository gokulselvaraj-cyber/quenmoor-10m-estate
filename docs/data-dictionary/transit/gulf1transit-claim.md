# Gulf1Transit Claim

The nightly batch picks up open gulf1transit claim records and carries them into the bordereau extract.
Every change to a gulf1transit claim is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| transit ref | str | 16 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| created by | str | 12 |
| broker ref | str | 14 |
| country code | code | 2 |
| port of loading | str | 5 |
| line count | int | 5 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |

Owner: Claims team.
