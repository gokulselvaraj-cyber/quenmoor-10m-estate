# Iberia1Marine Manifest

The nightly batch picks up open iberia1marine manifest records and carries them into the bordereau extract.
Every change to a iberia1marine manifest is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| marine ref | str | 16 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| created ts | ts | 26 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |

Owner: Operations team.
